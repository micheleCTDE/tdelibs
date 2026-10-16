/*
    Copyright (C) 2002 Nikolas Zimmermann <wildfox@kde.org>
    This file is part of the KDE project

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#include <tqdom.h>
#include <tqfile.h>
#include <tqcolor.h>
#include <tqimage.h>
#include <tqwmatrix.h>
#include <tqregexp.h>

#include <kmdcodec.h>

#include <float.h>
#include <limits.h>

#include <zlib.h>

#include "ksvgiconpainter.h"
#include "ksvgiconengine.h"

class KSVGIconEngineHelper
{
public:
	KSVGIconEngineHelper(KSVGIconEngine *engine)
	{
		m_engine = engine;
		m_maxEmbeddedImageDataSize = -1;
	}

	~KSVGIconEngineHelper()
	{
	}

	double toPixel(const TQString &s, bool hmode)
	{
		return m_engine->painter()->toPixel(s, hmode);
	}

	ArtGradientStop *parseGradientStops(TQDomElement element, int &offsets)
	{
		if (!element.hasChildNodes())
			return nullptr;

		TQValueList<ArtGradientStop> stopList;

		float oldOffset = -1, newOffset = -1;
		for(TQDomNode node = element.firstChild(); !node.isNull(); node = node.nextSibling())
		{
			TQDomElement element = node.toElement();
			if(element.isNull() || element.tagName() != "stop")
				continue;

			oldOffset = newOffset;
			TQString temp = element.attribute("offset");

			if(temp.contains("%"))
			{
				temp = temp.left(temp.length() - 1);
				newOffset = temp.toFloat() / 100.0;
			}
			else
				newOffset = temp.toFloat();

			// Spec  skip double offset specifications
			if(oldOffset == newOffset)
				continue;

			offsets++;
			stopList.append(ArtGradientStop());

			ArtGradientStop &stop = stopList.last();

			stop.offset = newOffset;

			TQString parseOpacity;
			TQString parseColor;

			if(element.hasAttribute("stop-opacity"))
				parseOpacity = element.attribute("stop-opacity");

			if(element.hasAttribute("stop-color"))
				parseColor = element.attribute("stop-color");

			if(parseOpacity.isEmpty() || parseColor.isEmpty())
			{
				TQString style = element.attribute("style");

				TQStringList substyles = TQStringList::split(';', style);
				for(TQStringList::Iterator it = substyles.begin(); it != substyles.end(); ++it)
				{
					int separator = (*it).find(':');
					if(separator < 0)
						continue;

					TQString command = (*it).left(separator).stripWhiteSpace();
					TQString params = (*it).mid(separator + 1).stripWhiteSpace();

					if(command == "stop-color")
					{
						parseColor = params;

						if(!parseOpacity.isEmpty())
							break;
					}
					else if(command == "stop-opacity")
					{
						parseOpacity = params;

						if(!parseColor.isEmpty())
							break;
					}
				}
			}

			// Parse color using KSVGIconPainter (which uses Qt)
			// Supports all svg-needed color formats
			TQColor qStopColor = m_engine->painter()->parseColor(parseColor);

			// Convert in a libart suitable form
			TQ_UINT32 stopColor = m_engine->painter()->toArtColor(qStopColor);

			int opacity = m_engine->painter()->parseOpacity(parseOpacity);

			TQ_UINT32 rgba = (stopColor << 8) | opacity;
			TQ_UINT32 r, g, b, a;

			// Convert from separated to premultiplied alpha
			a = rgba & 0xff;
			r = (rgba >> 24) * a + 0x80;
			r = (r + (r >> 8)) >> 8;
			g = ((rgba >> 16) & 0xff) * a + 0x80;
			g = (g + (g >> 8)) >> 8;
			b = ((rgba >> 8) & 0xff) * a + 0x80;
			b = (b + (b >> 8)) >> 8;

			stop.color[0] = ART_PIX_MAX_FROM_8(r);
			stop.color[1] = ART_PIX_MAX_FROM_8(g);
			stop.color[2] = ART_PIX_MAX_FROM_8(b);
			stop.color[3] = ART_PIX_MAX_FROM_8(a);
		}

		if (stopList.isEmpty())
			return nullptr;

		ArtGradientStop *stops = new ArtGradientStop[stopList.count()];

		TQValueList<ArtGradientStop>::iterator it = stopList.begin();
		TQValueList<ArtGradientStop>::iterator end = stopList.end();

		for (int i = 0; it != end; ++i, ++it)
			stops[i] = *it;

		return stops;
	}

	TQPointArray parsePoints(TQString points)
	{
		if(points.isEmpty())
			return TQPointArray();

		points = points.simplifyWhiteSpace();

		if(points.contains(",,") || points.contains(", ,"))
			return TQPointArray();

		points.replace(',', ' ');
		points.replace('\r', TQString());
		points.replace('\n', TQString());

		points = points.simplifyWhiteSpace();

		TQStringList pointList = TQStringList::split(' ', points);
		if(pointList.count() < 2 || (pointList.count() % 2) != 0)
			return TQPointArray();

		TQPointArray array(pointList.count() / 2);
		int i = 0;
		TQStringList::Iterator it = pointList.begin();
		while(it != pointList.end())
		{
			bool okX = false;
			bool okY = false;
			float x = (*it).toFloat(&okX);
			++it;
			float y = (*it).toFloat(&okY);
			++it;

			if(!okX || !okY)
				return TQPointArray();

			array.setPoint(i, static_cast<int>(x), static_cast<int>(y));
			++i;
		}

		return array;
	}

	void setMaxEmbeddedImageDataSize(int size)
	{
		m_maxEmbeddedImageDataSize = size < 0 ? -1 : size;
	}

	bool decodeEmbeddedImage(const TQString &href, TQByteArray &output) const
	{
		static const char dataImagePrefix[] = "data:image/";
		static const char base64Marker[] = ";base64,";
		const int prefixLength = sizeof(dataImagePrefix) - 1;
		const int markerLength = sizeof(base64Marker) - 1;

		if (!href.startsWith(dataImagePrefix))
			return false;

		const int markerPosition = href.find(base64Marker, prefixLength);
		if (markerPosition <= prefixLength)
			return false;

		const int mediaTypeEnd = href.find(';', prefixLength);
		if (mediaTypeEnd <= prefixLength || mediaTypeEnd > markerPosition)
			return false;

		// Validate the MIME subtype and keep the header ASCII and whitespace-free.
		for (int i = prefixLength; i < markerPosition; ++i)
		{
			const unsigned int ch = href[i].unicode();
			if (ch <= 0x20 || ch >= 0x7f || ch == ',')
				return false;
			if (i < mediaTypeEnd &&
			    !((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
			      (ch >= '0' && ch <= '9') || ch == '!' || ch == '#' ||
			      ch == '$' || ch == '%' || ch == '&' || ch == '*' ||
			      ch == '\'' || ch == '+' || ch == '-' || ch == '.' ||
			      ch == '^' || ch == '_' || ch == '`' || ch == '|' || ch == '~'))
				return false;
		}

		const int payloadPosition = markerPosition + markerLength;
		const int encodedLength = href.length() - payloadPosition;
		if ((encodedLength % 4) != 0)
			return false;

		int padding = 0;
		while (padding < encodedLength &&
		       href[payloadPosition + encodedLength - padding - 1] == '=')
			++padding;
		if (padding > 2)
			return false;

		for (int i = 0; i < encodedLength; ++i)
		{
			const unsigned int ch = href[payloadPosition + i].unicode();
			const bool base64Char = (ch >= 'A' && ch <= 'Z') ||
			                        (ch >= 'a' && ch <= 'z') ||
			                        (ch >= '0' && ch <= '9') ||
			                        ch == '+' || ch == '/';
			if (base64Char)
			{
				if (i >= encodedLength - padding)
					return false;
			}
		else if (ch != '=' || i < encodedLength - padding)
				return false;
		}

		const unsigned int decodedLength =
			static_cast<unsigned int>(encodedLength / 4) * 3 - padding;

		// Canonical base64 requires unused low bits in the final symbol to be zero.
		if (padding > 0)
		{
			const TQChar last = href[payloadPosition + encodedLength - padding - 1];
			unsigned int value;
			if (last >= 'A' && last <= 'Z')
				value = last.unicode() - 'A';
			else if (last >= 'a' && last <= 'z')
				value = last.unicode() - 'a' + 26;
			else if (last >= '0' && last <= '9')
				value = last.unicode() - '0' + 52;
			else if (last == '+')
				value = 62;
			else
				value = 63;
			if ((padding == 1 && (value & 0x03)) ||
			    (padding == 2 && (value & 0x0f)))
				return false;
		}

		if (m_maxEmbeddedImageDataSize >= 0)
		{
			const unsigned int maxDecoded = m_maxEmbeddedImageDataSize;
			const unsigned int groups = maxDecoded / 3 + (maxDecoded % 3 != 0);
			const unsigned int maxEncoded = groups > static_cast<unsigned int>(INT_MAX / 4)
				? static_cast<unsigned int>(INT_MAX) : groups * 4;
			if (static_cast<unsigned int>(encodedLength) > maxEncoded ||
			    decodedLength > maxDecoded)
				return false;
		}

		// Only accepted input is copied or converted to UTF-8.
		TQCString input = href.mid(payloadPosition).utf8();
		KCodecs::base64Decode(input, output);
		if (output.size() != static_cast<int>(decodedLength) ||
		    (m_maxEmbeddedImageDataSize >= 0 &&
		     output.size() > m_maxEmbeddedImageDataSize))
		{
			output.resize(0);
			return false;
		}
		return true;
	}

	void parseTransform(const TQString &transform)
	{
		// Combine new and old matrix
		TQWMatrix matrix = m_engine->painter()->parseTransform(transform);

		TQWMatrix *current = m_engine->painter()->worldMatrix();
		*current = matrix * *current;
	}

	void parseCommonAttributes(TQDomNode &node)
	{
		// Set important default attributes
		m_engine->painter()->setFillColor("black");
		m_engine->painter()->setStrokeColor("none");
		m_engine->painter()->setStrokeDashArray("");
		m_engine->painter()->setStrokeWidth(1);
		m_engine->painter()->setJoinStyle("");
		m_engine->painter()->setCapStyle("");
	//	m_engine->painter()->setFillOpacity(255, true);
	//	m_engine->painter()->setStrokeOpacity(255, true);

		// Collect parent node's attributes
		TQPtrList<TQDomNamedNodeMap> applyList;
		applyList.setAutoDelete(true);

		TQDomNode shape = node.parentNode();
		for(; !shape.isNull() ; shape = shape.parentNode())
			applyList.prepend(new TQDomNamedNodeMap(shape.attributes()));

		// Apply parent attributes
		for(TQDomNamedNodeMap *map = applyList.first(); map != nullptr; map = applyList.next())
		{
			TQDomNamedNodeMap attr = *map;

			for(unsigned int i = 0; i < attr.count(); i++)
			{
				TQString name, value;

				name = attr.item(i).nodeName().lower();
				value = attr.item(i).nodeValue();

				if(name == "transform")
					parseTransform(value);
				else if(name == "style")
					parseStyle(value);
				else
					parsePA(name, value);
			}
		}

		// Apply local attributes
		TQDomNamedNodeMap attr = node.attributes();

		for(unsigned int i = 0; i < attr.count(); i++)
		{
			TQDomNode current = attr.item(i);

			if(current.nodeName().lower() == "transform")
				parseTransform(current.nodeValue());
			else if(current.nodeName().lower() == "style")
				parseStyle(current.nodeValue());
			else
				parsePA(current.nodeName().lower(), current.nodeValue());
		}
	}

	bool handleTags(TQDomElement element, bool paint)
	{
		if(element.attribute("display") == "none")
			return false;
		if(element.tagName() == "linearGradient")
		{
			ArtGradientLinear *gradient = new ArtGradientLinear();

			int offsets = -1;
			gradient->stops = parseGradientStops(element, offsets);
			gradient->n_stops = offsets + 1;
			if(!gradient->stops || gradient->n_stops <= 0)
			{
				delete gradient;
				return true;
			}

			TQString spread = element.attribute("spreadMethod");
			if(spread == "repeat")
				gradient->spread = ART_GRADIENT_REPEAT;
			else if(spread == "reflect")
				gradient->spread = ART_GRADIENT_REFLECT;
			else
				gradient->spread = ART_GRADIENT_PAD;

			m_engine->painter()->addLinearGradient(element.attribute("id"), gradient);
			m_engine->painter()->addLinearGradientElement(gradient, element);
			return true;
		}
		else if(element.tagName() == "radialGradient")
		{
			ArtGradientRadial *gradient = new ArtGradientRadial();

			int offsets = -1;
			gradient->stops = parseGradientStops(element, offsets);
			gradient->n_stops = offsets + 1;
			if(!gradient->stops || gradient->n_stops <= 0)
			{
				delete gradient;
				return true;
			}

			m_engine->painter()->addRadialGradient(element.attribute("id"), gradient);
			m_engine->painter()->addRadialGradientElement(gradient, element);
			return true;
		}

		if(!paint)
			return true;

		// TODO: Default attribute values
		if(element.tagName() == "rect")
		{
			double x = toPixel(element.attribute("x"), true);
			double y = toPixel(element.attribute("y"), false);
			double w = toPixel(element.attribute("width"), true);
			double h = toPixel(element.attribute("height"), false);

			double rx = 0.0;
			double ry = 0.0;

			if(element.hasAttribute("rx"))
				rx = toPixel(element.attribute("rx"), true);

			if(element.hasAttribute("ry"))
				ry = toPixel(element.attribute("ry"), false);

			m_engine->painter()->drawRectangle(x, y, w, h, rx, ry);
		}
		else if(element.tagName() == "switch")
		{
			TQDomNode iterate = element.firstChild();

			while(!iterate.isNull())
			{
				// Reset matrix
				m_engine->painter()->setWorldMatrix(new TQWMatrix(m_initialMatrix));

				// Parse common attributes, style / transform
				parseCommonAttributes(iterate);

				if(handleTags(iterate.toElement(), true))
					return true;
				iterate = iterate.nextSibling();
			}
			return true;
		}
		else if(element.tagName() == "g" || element.tagName() == "defs")
		{
			TQDomNode iterate = element.firstChild();

			while(!iterate.isNull())
			{
				// Reset matrix
				m_engine->painter()->setWorldMatrix(new TQWMatrix(m_initialMatrix));

				// Parse common attributes, style / transform
				parseCommonAttributes(iterate);

				handleTags(iterate.toElement(), (element.tagName() == "defs") ? false : true);
				iterate = iterate.nextSibling();
			}
			return true;
		}
		else if(element.tagName() == "line")
		{
			double x1 = toPixel(element.attribute("x1"), true);
			double y1 = toPixel(element.attribute("y1"), false);
			double x2 = toPixel(element.attribute("x2"), true);
			double y2 = toPixel(element.attribute("y2"), false);

			m_engine->painter()->drawLine(x1, y1, x2, y2);
			return true;
		}
		else if(element.tagName() == "circle")
		{
			double cx = toPixel(element.attribute("cx"), true);
			double cy = toPixel(element.attribute("cy"), false);

			double r = toPixel(element.attribute("r"), true); // TODO: horiz correct?

			m_engine->painter()->drawEllipse(cx, cy, r, r);
			return true;
		}
		else if(element.tagName() == "ellipse")
		{
			double cx = toPixel(element.attribute("cx"), true);
			double cy = toPixel(element.attribute("cy"), false);

			double rx = toPixel(element.attribute("rx"), true);
			double ry = toPixel(element.attribute("ry"), false);

			m_engine->painter()->drawEllipse(cx, cy, rx, ry);
			return true;
		}
		else if(element.tagName() == "polyline")
		{
			TQPointArray polyline = parsePoints(element.attribute("points"));
			m_engine->painter()->drawPolyline(polyline);
			return true;
		}
		else if(element.tagName() == "polygon")
		{
			TQPointArray polygon = parsePoints(element.attribute("points"));
			m_engine->painter()->drawPolygon(polygon);
			return true;
		}
		else if(element.tagName() == "path")
		{
			bool filled = true;

			if(element.hasAttribute("fill") && element.attribute("fill").contains("none"))
				filled = false;

			if(element.attribute("style").contains("fill") && element.attribute("style").stripWhiteSpace().contains("fill:none"))
				filled = false;

			m_engine->painter()->drawPath(element.attribute("d"), filled);
			return true;
		}
		else if(element.tagName() == "image")
		{
			double x = toPixel(element.attribute("x"), true);
			double y = toPixel(element.attribute("y"), false);
			double w = toPixel(element.attribute("width"), true);
			double h = toPixel(element.attribute("height"), false);

			TQString href = element.attribute("xlink:href");

			TQImage image;
			if(href.startsWith("data:"))
			{
				TQByteArray output;
				if (decodeEmbeddedImage(href, output))
					image.loadFromData(output);
			}
			else if(m_engine->allowExternalImages())
				image.load(href);

			if (!image.isNull())
			{
				// Scale, if needed
				if(image.width() != (int) w || image.height() != (int) h)
					image = image.smoothScale((int) w, (int) h, TQImage::ScaleFree);

				m_engine->painter()->drawImage(x, y, image);
			}

			return true;
		}
		return false;
	}

	void parseStyle(const TQString &style)
	{
		TQStringList substyles = TQStringList::split(';', style);
		for(TQStringList::Iterator it = substyles.begin(); it != substyles.end(); ++it)
		{
			int separator = (*it).find(':');
			if(separator < 0)
				continue;

			TQString command = (*it).left(separator).stripWhiteSpace();
			TQString params = (*it).mid(separator + 1).stripWhiteSpace();
			parsePA(command, params);
		}
	}

	void parsePA(const TQString &command, const TQString &value)
	{
		if(command == "stroke-width") // TODO: horiz:false correct?
			m_engine->painter()->setStrokeWidth(toPixel(value, false));
		else if(command == "stroke-miterlimit")
			m_engine->painter()->setStrokeMiterLimit(value);
		else if(command == "stroke-linecap")
			m_engine->painter()->setCapStyle(value);
		else if(command == "stroke-linejoin")
			m_engine->painter()->setJoinStyle(value);
		else if(command == "stroke-dashoffset")
			m_engine->painter()->setStrokeDashOffset(value);
		else if(command == "stroke-dasharray" && value != "none")
			m_engine->painter()->setStrokeDashArray(value);
		else if(command == "stroke")
			m_engine->painter()->setStrokeColor(value);
		else if(command == "fill")
			m_engine->painter()->setFillColor(value);
		else if(command == "fill-rule")
			m_engine->painter()->setFillRule(value);
		else if(command == "fill-opacity" || command == "stroke-opacity" || command == "opacity")
		{
			if(command == "fill-opacity")
				m_engine->painter()->setFillOpacity(value);
			else if(command == "stroke-value")
				m_engine->painter()->setStrokeOpacity(value);
			else
			{
				m_engine->painter()->setOpacity(value);
				m_engine->painter()->setFillOpacity(value);
				m_engine->painter()->setStrokeOpacity(value);
			}
		}
	}

private:
	friend class KSVGIconEngine;

	KSVGIconEngine *m_engine;
	TQWMatrix m_initialMatrix;
	int m_maxEmbeddedImageDataSize;
};

struct KSVGIconEngine::Private
{
	KSVGIconPainter *painter;
	KSVGIconEngineHelper *helper;

	double width;
	double height;
	bool allowExternalImages;
};

KSVGIconEngine::KSVGIconEngine() : d(new Private())
{
	d->painter = nullptr;
	d->helper = new KSVGIconEngineHelper(this);

	d->width = 0.0;
	d->height = 0.0;
	d->allowExternalImages = true;
}

KSVGIconEngine::~KSVGIconEngine()
{
	if(d->painter)
		delete d->painter;

	delete d->helper;

	delete d;
}

bool KSVGIconEngine::load(int width, int height, const TQString &path)
{
	if(path.isNull() || width <= 0 || height <= 0)
		return false;

	TQDomDocument svgDocument("svg");
	TQFile file(path);
	bool parsed = false;

	if(path.right(3).upper() == "SVG")
	{
		// Open SVG Icon
		if(!file.open(IO_ReadOnly))
			return false;

		parsed = svgDocument.setContent(&file);
	}
	else // SVGZ
	{
		gzFile svgz = gzopen(path.latin1(), "ro");
		if(!svgz)
			return false;

		TQCString data;
		bool done = false;
		int length = 0;

		while(!done)
		{
			data.resize(length + 1025);
			int ret = gzread(svgz, data.data() + length, 1024);
			if(ret == 0)
				done = true;
			else if(ret == -1)
			{
				gzclose(svgz);
				return false;
			}
			else
				length += ret;
		}

		gzclose(svgz);
		data.resize(length + 1);
		data[length] = '\0';
		parsed = svgDocument.setContent(data);
	}

	if(!parsed)
		return false;

	return loadDocument(width, height, svgDocument);
}

bool KSVGIconEngine::loadData(int width, int height, const TQByteArray &data)
{
	if(data.size() == 0 || width <= 0 || height <= 0)
		return false;

	TQDomDocument svgDocument("svg");
	if(!svgDocument.setContent(data))
		return false;

	return loadDocument(width, height, svgDocument);
}

void KSVGIconEngine::setAllowExternalImages(bool allow)
{
	d->allowExternalImages = allow;
}

bool KSVGIconEngine::allowExternalImages() const
{
	return d->allowExternalImages;
}

void KSVGIconEngine::setMaxEmbeddedImageDataSize(int size)
{
	d->helper->setMaxEmbeddedImageDataSize(size);
}

bool KSVGIconEngine::loadDocument(int width, int height, const TQDomDocument &svgDocument)
{
	// Check for root element
	TQDomElement rootElement = svgDocument.documentElement();
	TQString rootName = rootElement.tagName().lower();
	if(rootElement.isNull() || (rootName != "svg" && !rootName.endsWith(":svg")))
		return false;

	bool hasViewBox = rootElement.hasAttribute("viewBox");
	double viewBoxX = 0.0;
	double viewBoxY = 0.0;
	double viewBoxWidth = 0.0;
	double viewBoxHeight = 0.0;
	double viewBoxRatioW = 0.0;
	double viewBoxRatioH = 0.0;
	if(hasViewBox)
	{
		TQString viewBox = rootElement.attribute("viewBox").simplifyWhiteSpace();
		TQString number = "[+-]?([0-9]+\\.?[0-9]*|\\.[0-9]+)([eE][+-]?[0-9]+)?";
		TQString separator = "([\\s]*,[\\s]*|[\\s]+)";
		TQRegExp viewBoxPattern(
			"^[\\s]*" + number + separator + number + separator +
			number + separator + number + "[\\s]*$");
		if(!viewBoxPattern.exactMatch(viewBox))
			return false;

		TQStringList points = TQStringList::split(TQRegExp("[,\\s]+"), viewBox);
		if(points.count() != 4)
			return false;

		bool okX = false;
		bool okY = false;
		bool okWidth = false;
		bool okHeight = false;
		viewBoxX = points[0].toDouble(&okX);
		viewBoxY = points[1].toDouble(&okY);
		viewBoxWidth = points[2].toDouble(&okWidth);
		viewBoxHeight = points[3].toDouble(&okHeight);
		if(!okX || !okY || !okWidth || !okHeight ||
			!(viewBoxWidth > 0.0) || !(viewBoxHeight > 0.0) ||
			!(viewBoxX <= DBL_MAX && viewBoxX >= -DBL_MAX) ||
			!(viewBoxY <= DBL_MAX && viewBoxY >= -DBL_MAX) ||
			viewBoxWidth > DBL_MAX || viewBoxHeight > DBL_MAX)
			return false;

		viewBoxRatioW = width / viewBoxWidth;
		viewBoxRatioH = height / viewBoxHeight;
		if(!(viewBoxRatioW > 0.0) || !(viewBoxRatioH > 0.0) ||
			viewBoxRatioW > DBL_MAX || viewBoxRatioH > DBL_MAX)
			return false;
	}

	if(d->painter)
	{
		delete d->painter;
		d->painter = 0;
	}

	// Create icon painter
	d->painter = new KSVGIconPainter(width, height);

	// Detect width and height. Percentage values are relative to the requested
	// viewport, which KSVGIconPainter::toPixel() already handles.
	d->width = width; // default for no width -> 100% case
	if(rootElement.hasAttribute("width"))
	{
		double svgWidth = d->helper->toPixel(rootElement.attribute("width"), true);
		if(svgWidth > 0.0)
			d->width = svgWidth;
	}

	d->height = height; // default for no height -> 100% case
	if(rootElement.hasAttribute("height"))
	{
		double svgHeight = d->helper->toPixel(rootElement.attribute("height"), false);
		if(svgHeight > 0.0)
			d->height = svgHeight;
	}

	// Create icon painter
	d->painter->setDrawWidth(static_cast<int>(d->width));
	d->painter->setDrawHeight(static_cast<int>(d->height));

	// Set viewport clipping rect
	d->painter->setClippingRect(0, 0, width, height);

	// Apply viewbox
	if(hasViewBox)
	{
		d->width = viewBoxWidth;
		d->height = viewBoxHeight;

		d->painter->worldMatrix()->scale(viewBoxRatioW, viewBoxRatioH);
		d->painter->worldMatrix()->translate(-viewBoxX, -viewBoxY);
	}
	else
	{
		// Fit into 'width' and 'height'
		double ratiow = width / d->width;
		double ratioh = height / d->height;

		d->painter->worldMatrix()->scale(ratiow, ratioh);
	}

	TQWMatrix initialMatrix = *d->painter->worldMatrix();
	d->helper->m_initialMatrix = initialMatrix;

	// Apply transform
	if(rootElement.hasAttribute("transform"))
		d->helper->parseTransform(rootElement.attribute("transform"));

	// Go through all elements
	TQDomNode svgNode = rootElement.firstChild();
	while(!svgNode.isNull())
	{
		TQDomElement svgChild = svgNode.toElement();
		if(!svgChild.isNull())
		{
			d->helper->parseCommonAttributes(svgNode);
			d->helper->handleTags(svgChild, true);
		}

		svgNode = svgNode.nextSibling();

		// Reset matrix
		d->painter->setWorldMatrix(new TQWMatrix(initialMatrix));
	}

	d->painter->finish();

	return true;
}

KSVGIconPainter *KSVGIconEngine::painter()
{
	return d->painter;
}

TQImage *KSVGIconEngine::image()
{
	return d->painter->image();
}

double KSVGIconEngine::width()
{
	return d->width;
}

double KSVGIconEngine::height()
{
	return d->height;
}
