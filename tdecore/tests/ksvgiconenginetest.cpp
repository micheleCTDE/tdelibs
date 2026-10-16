/*
    Regression tests for KSVGIconEngine byte-array loading.

    These checks are intentionally small and dependency-free so malformed SVG
    supplied by TDEHTML can be exercised without a browser process.
*/

#include "svgicons/ksvgiconengine.h"

#include <tqcolor.h>
#include <tqbuffer.h>
#include <tqcstring.h>
#include <tqimage.h>
#include <tqstring.h>

#include <kmdcodec.h>
#include <tdetempfile.h>
#include <tdeinstance.h>

#include <stdio.h>
#include <string.h>

static TQByteArray bytes(const TQString &text)
{
    TQCString utf8 = text.utf8();
    TQByteArray data(utf8.length());
    if (data.size())
        memcpy(data.data(), utf8.data(), data.size());
    return data;
}

static bool checkRender(const char *name, const TQString &svg, int width = 64, int height = 32)
{
    fprintf(stderr, "RUN: %s\n", name);
    fflush(stderr);

    KSVGIconEngine engine;
    if (!engine.loadData(width, height, bytes(svg))) {
        fprintf(stderr, "%s: loadData() failed\n", name);
        return false;
    }

    TQImage *image = engine.image();
    if (!image) {
        fprintf(stderr, "%s: image() returned null\n", name);
        return false;
    }

    bool ok = !image->isNull() && image->width() == width && image->height() == height;
    if (!ok) {
        fprintf(stderr, "%s: unexpected output image size %dx%d\n",
                name, image->width(), image->height());
    }
    delete image;
    return ok;
}

static bool checkRejected(const char *name, const TQString &svg)
{
    fprintf(stderr, "RUN: %s\n", name);
    fflush(stderr);

    KSVGIconEngine engine;
    if (engine.loadData(64, 32, bytes(svg))) {
        fprintf(stderr, "%s: invalid input was accepted\n", name);
        return false;
    }
    return true;
}

static TQByteArray sampleImageData()
{
    TQImage source(1, 1, 32);
    source.setPixel(0, 0, tqRgba(255, 0, 255, 255));

    TQByteArray data;
    TQBuffer buffer(data);
    if (!buffer.open(IO_WriteOnly) || !source.save(&buffer, "PNG"))
        return TQByteArray();
    buffer.close();
    return data;
}

static TQString embeddedImageURI(const TQByteArray &imageData)
{
    TQByteArray encoded;
    KCodecs::base64Encode(imageData, encoded);
    return TQString::fromLatin1("data:image/png;base64,") +
           TQString::fromLatin1(encoded.data(), encoded.size());
}

static bool checkEmbeddedImage(const char *name, const TQString &uri,
                              int maxDecodedSize, bool expectedVisible)
{
    fprintf(stderr, "RUN: %s\n", name);
    fflush(stderr);

    TQString svg = TQString::fromLatin1(
        "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        "xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"20\" height=\"20\">"
        "<image x=\"0\" y=\"0\" width=\"20\" height=\"20\" "
        "xlink:href=\"%1\"/></svg>").arg(uri);

    KSVGIconEngine engine;
    engine.setAllowExternalImages(false);
    if (maxDecodedSize >= 0)
        engine.setMaxEmbeddedImageDataSize(maxDecodedSize);
    if (!engine.loadData(20, 20, bytes(svg))) {
        fprintf(stderr, "%s: SVG failed to load\n", name);
        return false;
    }

    TQImage *image = engine.image();
    if (!image || image->isNull()) {
        fprintf(stderr, "%s: no rendered image\n", name);
        delete image;
        return false;
    }

    const TQRgb pixel = image->pixel(10, 10);
    const bool visible = tqAlpha(pixel) != 0 && tqRed(pixel) > 200 && tqBlue(pixel) > 200;
    delete image;
    if (visible != expectedVisible) {
        fprintf(stderr, "%s: embedded image visibility was %s, expected %s\n",
                name, visible ? "visible" : "transparent",
                expectedVisible ? "visible" : "transparent");
        return false;
    }
    return true;
}

static bool checkEmbeddedImageDataPolicy()
{
    const TQByteArray imageData = sampleImageData();
    const TQString validURI = embeddedImageURI(imageData);
    bool ok = true;

    ok &= checkEmbeddedImage("embedded-image-default-unlimited", validURI, -1, true);
    ok &= checkEmbeddedImage("embedded-image-under-limit", validURI, 1024, true);
    ok &= checkEmbeddedImage("embedded-image-at-limit", validURI, imageData.size(), true);

    TQByteArray oversizedImageData(imageData.size() + 1);
    memcpy(oversizedImageData.data(), imageData.data(), imageData.size());
    oversizedImageData[imageData.size()] = '\0';
    ok &= checkEmbeddedImage("embedded-image-over-limit",
                             embeddedImageURI(oversizedImageData), imageData.size(), false);

    // The PNG's canonical payload exceeds the derived eight-byte maximum for
    // a six-byte decoded limit.
    ok &= checkEmbeddedImage("embedded-image-over-encoded-limit", validURI, 6, false);

    TQString invalidCharacterURI = validURI;
    const int payloadStart = invalidCharacterURI.find(',') + 1;
    invalidCharacterURI[payloadStart] = '!';
    ok &= checkEmbeddedImage("embedded-image-invalid-character", invalidCharacterURI, 1024, false);

    TQString invalidQuartetURI = validURI;
    invalidQuartetURI.truncate(invalidQuartetURI.length() - 1);
    ok &= checkEmbeddedImage("embedded-image-invalid-quartet", invalidQuartetURI, 1024, false);

    ok &= checkEmbeddedImage("embedded-image-misplaced-padding",
        "data:image/png;base64,=" + validURI.mid(validURI.find(',') + 1), 1024, false);
    ok &= checkEmbeddedImage("embedded-image-excessive-padding",
        "data:image/png;base64,A===", 1024, false);
    ok &= checkEmbeddedImage("embedded-image-non-image-type",
        "data:text/plain;base64," + validURI.mid(validURI.find(',') + 1), 1024, false);
    ok &= checkEmbeddedImage("embedded-image-missing-base64-marker",
        "data:image/png," + validURI.mid(validURI.find(',') + 1), 1024, false);

    return ok;
}

static bool checkViewBoxFailurePreservesPainter()
{
    fprintf(stderr, "RUN: viewbox-failure-preserves-painter\n");
    fflush(stderr);

    KSVGIconEngine engine;
    const TQString validSVG = TQString::fromLatin1(
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"20\" height=\"20\">"
        "<rect width=\"20\" height=\"20\" fill=\"#ff0000\"/></svg>");
    if (!engine.loadData(20, 20, bytes(validSVG)))
        return false;

    TQImage *before = engine.image();
    if (!before || before->isNull()) {
        delete before;
        return false;
    }
    const TQRgb expected = before->pixel(10, 10);
    delete before;

    const TQString invalidSVGs[] = {
        TQString::fromLatin1(
            "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 broken 20\">"
            "<rect width=\"20\" height=\"20\" fill=\"#0000ff\"/></svg>"),
        TQString::fromLatin1(
            "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 5e-308 100\">"
            "<rect width=\"20\" height=\"20\" fill=\"#0000ff\"/></svg>")
    };
    for (unsigned int i = 0; i < sizeof(invalidSVGs) / sizeof(invalidSVGs[0]); ++i) {
        if (engine.loadData(20, 20, bytes(invalidSVGs[i]))) {
            fprintf(stderr, "viewbox-failure-preserves-painter: invalid SVG was accepted\n");
            return false;
        }

        TQImage *after = engine.image();
        const bool preserved = after && !after->isNull() && after->pixel(10, 10) == expected;
        delete after;
        if (!preserved) {
            fprintf(stderr, "viewbox-failure-preserves-painter: prior render was replaced\n");
            return false;
        }
    }
    return true;
}

static bool checkViewBoxOrigin(const char *name, const TQString &svg)
{
    fprintf(stderr, "RUN: %s\n", name);
    fflush(stderr);

    KSVGIconEngine engine;
    if (!engine.loadData(40, 30, bytes(svg))) {
        fprintf(stderr, "%s: SVG failed to load\n", name);
        return false;
    }

    TQImage *image = engine.image();
    if (!image || image->isNull()) {
        fprintf(stderr, "%s: no rendered image\n", name);
        delete image;
        return false;
    }

    const TQRgb inside = image->pixel(4, 3);
    const TQRgb outsideX = image->pixel(9, 3);
    const TQRgb outsideY = image->pixel(4, 7);
    const bool ok = tqRed(inside) > 200 && tqGreen(inside) < 50 && tqBlue(inside) > 200 &&
                    tqAlpha(outsideX) == 0 && tqAlpha(outsideY) == 0;
    if (!ok)
        fprintf(stderr, "%s: viewBox origin or nonuniform scaling was not applied\n", name);
    delete image;
    return ok;
}

static bool checkExternalImagePolicy()
{
    fprintf(stderr, "RUN: external-image-policy\n");
    fflush(stderr);

    KTempFile ppmFile(TQString::null, ".ppm");
    ppmFile.setAutoDelete(true);
    if (ppmFile.status() != 0) {
        fprintf(stderr, "external-image-policy: cannot create temporary PPM\n");
        return false;
    }

    // A 1x1 opaque magenta PPM used to check whether an external image is
    // actually loaded by the SVG engine.
    FILE *ppm = ppmFile.fstream();
    if (!ppm) {
        fprintf(stderr, "external-image-policy: cannot create temporary PPM\n");
        return false;
    }
    const char ppmData[] = "P6\n1 1\n255\n\377\000\377";
    if (fwrite(ppmData, 1, sizeof(ppmData) - 1, ppm) != sizeof(ppmData) - 1 ||
        !ppmFile.close()) {
        fprintf(stderr, "external-image-policy: cannot write temporary PPM\n");
        return false;
    }
    const TQString ppmPath = ppmFile.name();

    TQString svg = TQString::fromLatin1(
        "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        "xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"20\" height=\"20\">"
        "<image x=\"0\" y=\"0\" width=\"20\" height=\"20\" xlink:href=\"%1\"/>"
        "</svg>").arg(ppmPath);

    bool ok = true;

    // Preserve the historical behaviour by default.
    KSVGIconEngine defaultEngine;
    defaultEngine.setMaxEmbeddedImageDataSize(1);
    if (!defaultEngine.allowExternalImages()) {
        fprintf(stderr, "external-image-policy: external images are not enabled by default\n");
        ok = false;
    }
    else if (!defaultEngine.loadData(20, 20, bytes(svg))) {
        fprintf(stderr, "external-image-policy: default SVG failed to render\n");
        ok = false;
    }
    else {
        TQImage *image = defaultEngine.image();
        if (!image || image->isNull() || tqAlpha(image->pixel(10, 10)) == 0) {
            fprintf(stderr, "external-image-policy: default behaviour changed\n");
            ok = false;
        }
        delete image;
    }

    // Consumers handling untrusted content can explicitly disable it.
    KSVGIconEngine restrictedEngine;
    restrictedEngine.setAllowExternalImages(false);
    restrictedEngine.setMaxEmbeddedImageDataSize(1);
    if (restrictedEngine.allowExternalImages()) {
        fprintf(stderr, "external-image-policy: external images were not disabled\n");
        ok = false;
    }
    else if (!restrictedEngine.loadData(20, 20, bytes(svg))) {
        fprintf(stderr, "external-image-policy: restricted SVG failed to render\n");
        ok = false;
    }
    else {
        TQImage *image = restrictedEngine.image();
        if (!image || image->isNull() || tqAlpha(image->pixel(10, 10)) != 0) {
            fprintf(stderr, "external-image-policy: restricted SVG read a local file\n");
            ok = false;
        }
        delete image;
    }

    return ok;
}

int main()
{
    TDEInstance instance("ksvgiconenginetest");
    bool ok = true;

    ok &= checkRender("basic",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\" viewBox=\"0 0 64 32\">"
        "<rect width=\"64\" height=\"32\" fill=\"#336699\"/>"
        "</svg>");

    ok &= checkRender("gradient-whitespace",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<defs><linearGradient id=\"g\">\n"
        " <stop offset=\"0\" style=\"stop-color:#000000;stop-opacity:1\"/>\n"
        " <stop offset=\"1\" style=\"stop-color:#ffffff;stop-opacity:1\"/>\n"
        "</linearGradient></defs><rect width=\"64\" height=\"32\" fill=\"url(#g)\"/>"
        "</svg>");

    ok &= checkRender("odd-points",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<polygon points=\"1,30 32,1 63\"/><circle cx=\"32\" cy=\"16\" r=\"6\"/>"
        "</svg>");

    ok &= checkRender("malformed-style",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<rect width=\"64\" height=\"32\" style=\"fill:#ddeeff;broken-token;stroke:#000000\"/>"
        "</svg>");

    ok &= checkRender("malformed-transform",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<g transform=\"rotate() broken scale(\"><rect width=\"20\" height=\"20\"/></g>"
        "</svg>");

    ok &= checkRender("malformed-rgb",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<rect width=\"64\" height=\"32\" fill=\"rgb(1,2)\"/>"
        "</svg>");

    ok &= checkRender("valid-transform",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"32\">"
        "<g transform=\"translate(4,2) scale(1.2) rotate(5)\"><rect width=\"20\" height=\"10\"/></g>"
        "</svg>");

    ok &= checkRejected("malformed-xml",
        "<svg xmlns=\"http://www.w3.org/2000/svg\"><rect>");
    ok &= checkRejected("malformed-viewbox",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 broken 20\"><rect/></svg>");
    ok &= checkRejected("malformed-viewbox-separators",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"10,,20,100,100\"><rect/></svg>");
    ok &= checkRejected("wrong-viewbox-value-count",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 100\"><rect/></svg>");
    ok &= checkRejected("zero-viewbox-width",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 0 100\"><rect/></svg>");
    ok &= checkRejected("zero-viewbox-height",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 100 0\"><rect/></svg>");
    ok &= checkRejected("negative-viewbox-width",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 -100 100\"><rect/></svg>");
    ok &= checkRejected("overflowing-viewbox-width",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 1e999 100\"><rect/></svg>");

    ok &= checkExternalImagePolicy();
    ok &= checkEmbeddedImageDataPolicy();
    ok &= checkViewBoxFailurePreservesPainter();
    ok &= checkViewBoxOrigin("viewbox-nonzero-origin",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"10 20 100 100\">"
        "<rect x=\"10\" y=\"20\" width=\"20\" height=\"20\" fill=\"#ff00ff\"/>"
        "</svg>");
    ok &= checkViewBoxOrigin("viewbox-comma-nonzero-origin",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"10,20,100,100\">"
        "<rect x=\"10\" y=\"20\" width=\"20\" height=\"20\" fill=\"#ff00ff\"/>"
        "</svg>");
    ok &= checkViewBoxOrigin("viewbox-comma-whitespace-nonzero-origin",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"10, 20, 100, 100\">"
        "<rect x=\"10\" y=\"20\" width=\"20\" height=\"20\" fill=\"#ff00ff\"/>"
        "</svg>");
    ok &= checkViewBoxOrigin("viewbox-mixed-nonzero-origin",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"10 20,100 100\">"
        "<rect x=\"10\" y=\"20\" width=\"20\" height=\"20\" fill=\"#ff00ff\"/>"
        "</svg>");
    ok &= checkViewBoxOrigin("viewbox-zero-origin",
        "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 100 100\">"
        "<rect x=\"0\" y=\"0\" width=\"20\" height=\"20\" fill=\"#ff00ff\"/>"
        "</svg>");

    if (!ok)
        return 1;

    printf("KSVGIconEngine SVG data tests: PASS\n");
    return 0;
}
