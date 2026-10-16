/*
 * This file is part of the Trinity Desktop Environment.
 *
 * Copyright (C) 2026 The Trinity Desktop Project
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include <stdio.h>

#include <tdeapplication.h>
#include <tdecmdlineargs.h>
#include <tdehtml_part.h>
#include <tqvariant.h>

#include <kurl.h>

int main(int argc, char **argv)
{
    TDEApplication::disableAutoDcopRegistration();
    TDECmdLineArgs::init(argc, argv, "tdehtmldomintegerconversiontest", 0, 0, 0, 0);
    TDEApplication app;
    TDEHTMLPart part;
    part.setJScriptEnabled(true);
    part.begin(KURL("about:blank"));
    part.write("<html><body><div id='first'></div><div id='second'></div>"
               "<input id='input' value='abcde'><textarea id='textarea'>abcde</textarea>"
               "<select id='select'><option>one</option><option>two</option></select>"
               "<table id='table'><colgroup><col id='column' span='2147483648'>"
               "<col id='defaultColumn'></colgroup><tbody id='section'>"
               "<tr id='row'><td id='cell' colspan='2147483648' "
               "rowspan='999999999999999999999999999'>one</td></tr>"
               "<tr><td>two</td></tr></tbody></table>"
               "<ol id='ordered'><li id='item'>one</li></ol>"
               "</body></html>");
    part.end();

    part.executeScript(
        "var naturalImage = document.createElement('img');"
        "naturalImage.src = 'data:image/png;base64,"
        "iVBORw0KGgoAAAANSUhEUgAAAAIAAAADCAIAAAA2iEnWAAAAEElEQVR4nGP4z8AARAwoFABE0AX7pM/egAAAAABJRU5ErkJggg==';"
        "true;");
    for (int attempt = 0; attempt < 40; ++attempt) {
        if (part.executeScript("naturalImage.complete").toBool())
            break;
        app.processEvents(50);
    }
    const TQVariant naturalFallbackResult = part.executeScript(
        "var naturalImageReady = naturalImage.complete;"
        "var observed = 'ready=' + naturalImageReady;"
        "observed += ',missing=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.setAttribute('width', '5');"
        "naturalImage.setAttribute('height', '7');"
        "observed += ',valid=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.setAttribute('width', 'invalid');"
        "observed += ',invalid-width=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.removeAttribute('width');"
        "naturalImage.setAttribute('height', 'invalid');"
        "observed += ',invalid-height=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.setAttribute('width', '-1');"
        "naturalImage.removeAttribute('height');"
        "observed += ',negative-width=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.removeAttribute('width');"
        "naturalImage.setAttribute('height', '-1');"
        "observed += ',negative-height=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.setAttribute('width', '4294967296');"
        "naturalImage.removeAttribute('height');"
        "observed += ',overflow-width=' + naturalImage.width + ',' + naturalImage.height;"
        "naturalImage.removeAttribute('width');"
        "naturalImage.setAttribute('height', '4294967296');"
        "observed += ',overflow-height=' + naturalImage.width + ',' + naturalImage.height;"
        "observed;");
    if (naturalFallbackResult.toString() !=
        "ready=true,missing=2,3,valid=5,7,invalid-width=2,7,invalid-height=2,3,"
        "negative-width=2,3,negative-height=2,3,overflow-width=2,3,overflow-height=2,3")
    {
        fprintf(stderr, "image natural dimension fallback failed: %s\n",
                naturalFallbackResult.toString().latin1());
        return 1;
    }

    const TQVariant result = part.executeScript(
        "var first = document.body.item(Infinity) === document.getElementById('first');"
        "var second = document.body.item(4294967297) === document.getElementById('second');"
        "var iteratorZero = document.createNodeIterator(document.body, Infinity, null);"
        "var iteratorOne = document.createNodeIterator(document.body, 4294967297, null);"
        "var walkerZero = document.createTreeWalker(document.body, Infinity, null);"
        "var walkerOne = document.createTreeWalker(document.body, 4294967297, null);"
        "var input = document.getElementById('input');"
        "input.setSelectionRange(Infinity, Infinity);"
        "var inputZero = input.selectionStart === 0 && input.selectionEnd === 0;"
        "input.setSelectionRange(4294967297, 4294967298);"
        "var inputWrapped = input.selectionStart === 1 && input.selectionEnd === 2;"
        "input.selectionStart = 4294967296;"
        "var inputStartZero = input.selectionStart === 0;"
        "input.selectionEnd = 4294967296;"
        "var inputEndZero = input.selectionEnd === 0;"
        "input.tabIndex = 1e100;"
        "var inputTabIndexZero = input.tabIndex === 0;"
        "input.maxLength = 1e100;"
        "var inputMaxLengthZero = input.maxLength === 0;"
        "input.maxLength = 5;"
        "var maxLengthNegativeRejected = false;"
        "try { input.maxLength = -1; } catch (error) { maxLengthNegativeRejected = true; }"
        "var maxLengthNegativePreserved = input.maxLength === 5;"
        "var maxLengthOverflowRejected = false;"
        "try { input.maxLength = 2147483648; }"
        "catch (error) { maxLengthOverflowRejected = true; }"
        "var maxLengthOverflowPreserved = input.maxLength === 5;"
        "var select = document.getElementById('select');"
        "select.selectedIndex = 1;"
        "select.selectedIndex = 1e100;"
        "var selectedIndexZero = select.selectedIndex === 0;"
        "select.options.selectedIndex = 1e100;"
        "var optionsSelectedIndexZero = select.options.selectedIndex === 0;"
        "select.options.selectedIndex = 4294967297;"
        "var optionsSelectedIndexWrapped = select.options.selectedIndex === 1;"
        "select.options.selectedIndex = Infinity;"
        "var optionsSelectedIndexInfinityZero = select.options.selectedIndex === 0;"
        "var textarea = document.getElementById('textarea');"
        "textarea.setSelectionRange(Infinity, Infinity);"
        "var textareaZero = textarea.selectionStart === 0 && textarea.selectionEnd === 0;"
        "textarea.setSelectionRange(4294967297, 4294967298);"
        "var textareaWrapped = textarea.selectionStart === 1 && textarea.selectionEnd === 2;"
        "textarea.selectionStart = 4294967296;"
        "var textareaStartZero = textarea.selectionStart === 0;"
        "textarea.selectionEnd = 4294967296;"
        "var textareaEndZero = textarea.selectionEnd === 0;"
        "[first, second, iteratorZero.nextNode() === null, "
        "iteratorOne.nextNode() === document.body, walkerZero.nextNode() === null, "
        "walkerOne.nextNode() === document.getElementById('first'), inputZero, "
        "inputWrapped, inputStartZero, inputEndZero, textareaZero, textareaWrapped, "
        "textareaStartZero, textareaEndZero, inputTabIndexZero, inputMaxLengthZero, "
        "maxLengthNegativeRejected, maxLengthNegativePreserved, maxLengthOverflowRejected, "
        "maxLengthOverflowPreserved, selectedIndexZero, "
        "optionsSelectedIndexZero && optionsSelectedIndexWrapped && "
        "optionsSelectedIndexInfinityZero].join(',');");

    if (result.toString() != "true,true,true,true,true,true,true,true,true,true,"
                              "true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "DOM integer arguments did not use Web IDL conversion: %s\n",
                result.toString().latin1());
        return 1;
    }

    const TQVariant traversalExceptionResult = part.executeScript(
        "var itemValueError = {};"
        "var itemValueCalls = 0;"
        "var itemValueToStringCalls = 0;"
        "var itemValueErrorPreserved = false;"
        "try { document.body.item({valueOf: function() { itemValueCalls++; "
        "throw itemValueError; }, toString: function() { itemValueToStringCalls++; "
        "return '0'; }}); }"
        "catch (error) { itemValueErrorPreserved = error === itemValueError; }"
        "var itemStringError = {};"
        "var itemStringCalls = 0;"
        "var itemStringToStringCalls = 0;"
        "var itemStringErrorPreserved = false;"
        "try { document.body.item({valueOf: function() { itemStringCalls++; return {}; }, "
        "toString: function() { itemStringToStringCalls++; throw itemStringError; }}); }"
        "catch (error) { itemStringErrorPreserved = error === itemStringError; }"
        "var iteratorValueError = {};"
        "var iteratorValueCalls = 0;"
        "var iteratorValueToStringCalls = 0;"
        "var iteratorValueErrorPreserved = false;"
        "try { document.createNodeIterator(document.body, "
        "{valueOf: function() { iteratorValueCalls++; throw iteratorValueError; }, "
        "toString: function() { iteratorValueToStringCalls++; return '0'; }}, null); }"
        "catch (error) { iteratorValueErrorPreserved = error === iteratorValueError; }"
        "var customFilterError = {};"
        "var customFilterCalls = 0;"
        "var customFilterErrorPreserved = false;"
        "try { document.createNodeIterator(document.body, "
        "{valueOf: function() { customFilterCalls++; throw customFilterError; }}, "
        "{acceptNode: function() { return 1; }}); }"
        "catch (error) { customFilterErrorPreserved = error === customFilterError; }"
        "var iteratorStringError = {};"
        "var iteratorStringCalls = 0;"
        "var iteratorStringToStringCalls = 0;"
        "var iteratorStringErrorPreserved = false;"
        "try { document.createNodeIterator(document.body, "
        "{valueOf: function() { iteratorStringCalls++; return {}; }, "
        "toString: function() { iteratorStringToStringCalls++; "
        "throw iteratorStringError; }}, null); }"
        "catch (error) { iteratorStringErrorPreserved = error === iteratorStringError; }"
        "var walkerValueError = {};"
        "var walkerValueCalls = 0;"
        "var walkerValueToStringCalls = 0;"
        "var walkerValueErrorPreserved = false;"
        "try { document.createTreeWalker(document.body, "
        "{valueOf: function() { walkerValueCalls++; throw walkerValueError; }, "
        "toString: function() { walkerValueToStringCalls++; return '0'; }}, null); }"
        "catch (error) { walkerValueErrorPreserved = error === walkerValueError; }"
        "var walkerStringError = {};"
        "var walkerStringCalls = 0;"
        "var walkerStringToStringCalls = 0;"
        "var walkerStringErrorPreserved = false;"
        "try { document.createTreeWalker(document.body, "
        "{valueOf: function() { walkerStringCalls++; return {}; }, "
        "toString: function() { walkerStringToStringCalls++; "
        "throw walkerStringError; }}, null); }"
        "catch (error) { walkerStringErrorPreserved = error === walkerStringError; }"
        "[itemValueErrorPreserved, itemValueCalls, itemValueToStringCalls, "
        "itemStringErrorPreserved, itemStringCalls, itemStringToStringCalls, "
        "iteratorValueErrorPreserved, iteratorValueCalls, "
        "iteratorValueToStringCalls, customFilterErrorPreserved, customFilterCalls, "
        "iteratorStringErrorPreserved, iteratorStringCalls, "
        "iteratorStringToStringCalls, walkerValueErrorPreserved, "
        "walkerValueCalls, walkerValueToStringCalls, walkerStringErrorPreserved, "
        "walkerStringCalls, walkerStringToStringCalls].join(',');");
    if (traversalExceptionResult.toString() !=
        "true,1,0,true,1,1,true,1,0,true,1,true,1,1,true,1,0,true,1,1")
    {
        fprintf(stderr, "DOM traversal did not stop after coercion exceptions: %s\n",
                traversalExceptionResult.toString().latin1());
        return 1;
    }

    const TQVariant characterDataResult = part.executeScript(
        "var text = document.createTextNode('abc');"
        "var hugeOffsetResult = text.substringData(1e100, 1) === 'a';"
        "var wrappedCountResult = text.substringData(1, 4294967297) === 'b';"
        "var offset = {valueOf: function() { return 4294967297; }};"
        "text.insertData(offset, 'X');"
        "var insertResult = text.data === 'aXbc';"
        "text.deleteData(4294967297, 1);"
        "var deleteResult = text.data === 'abc';"
        "text.replaceData(4294967297, 1, 'X');"
        "var replaceResult = text.data === 'aXc';"
        "var negativeOffsetRejected = false;"
        "try { text.substringData(-1, 1); }"
        "catch (error) { negativeOffsetRejected = true; }"
        "var conversionError = {};"
        "var throwingOffset = {valueOf: function() { throw conversionError; }};"
        "var conversionErrorPreserved = false;"
        "try { text.insertData(throwingOffset, 'Z'); }"
        "catch (error) { conversionErrorPreserved = error === conversionError; }"
        "var splitText = document.createTextNode('xyz');"
        "var splitTail = splitText.splitText(1e100);"
        "var splitOffsetWrapped = splitText.data === '' && splitTail.data === 'xyz';"
        "var intactText = document.createTextNode('safe');"
        "var throwingSplitOffset = {valueOf: function() { throw conversionError; }};"
        "var splitExceptionPreserved = false;"
        "try { intactText.splitText(throwingSplitOffset); }"
        "catch (error) { splitExceptionPreserved = error === conversionError; }"
        "hugeOffsetResult && wrappedCountResult && insertResult && deleteResult && "
        "replaceResult && negativeOffsetRejected && conversionErrorPreserved && "
        "splitOffsetWrapped && splitExceptionPreserved && intactText.data === 'safe' && "
        "text.data === 'aXc';");
    if (characterDataResult.toString() != "true")
    {
        fprintf(stderr, "CharacterData methods did not use unsigned-long conversion: %s\n",
                characterDataResult.toString().latin1());
        return 1;
    }

    const TQVariant imageDimensionResult = part.executeScript(
        "var image = document.createElement('img');"
        "image.width = 1e100;"
        "var widthHugeWrapped = image.width === 0 && image.getAttribute('width') === '0';"
        "image.width = 4294967297;"
        "var widthModuloWrapped = image.width === 1 && image.getAttribute('width') === '1';"
        "image.height = 1e100;"
        "var heightHugeWrapped = image.height === 0 && image.getAttribute('height') === '0';"
        "image.height = 4294967297;"
        "var heightModuloWrapped = image.height === 1 && "
        "image.getAttribute('height') === '1';"
        "image.width = 4294967295;"
        "var widthUnsignedMaximum = image.getAttribute('width') === '4294967295' && "
        "image.width === 4294967295;"
        "image.height = -1;"
        "var heightNegativeWrapped = image.getAttribute('height') === '4294967295' && "
        "image.height === 4294967295;"
        "image.setAttribute('width', '-1');"
        "var widthInvalidFallback = image.width === 0;"
        "image.setAttribute('height', 'not-a-number');"
        "var heightInvalidFallback = image.height === 0;"
        "image.setAttribute('width', '4294967296');"
        "var widthOverflowFallback = image.width === 0;"
        "image.width = 7;"
        "var conversionError = {};"
        "var throwingWidth = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { image.width = throwingWidth; }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "var throwingString = {valueOf: function() { return {}; }, "
        "toString: function() { throw conversionError; }};"
        "var stringErrorPreserved = false;"
        "try { image.height = throwingString; }"
        "catch (error) { stringErrorPreserved = error === conversionError; }"
        "[widthHugeWrapped, widthModuloWrapped, heightHugeWrapped, "
        "heightModuloWrapped, widthUnsignedMaximum, heightNegativeWrapped, "
        "widthInvalidFallback, heightInvalidFallback, widthOverflowFallback, "
        "errorPreserved, "
        "stringErrorPreserved, image.width === 7, image.getAttribute('width') === '7', "
        "image.getAttribute('height') === 'not-a-number'].join(',');");
    if (imageDimensionResult.toString() !=
        "true,true,true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "image dimensions did not use safe unsigned conversion: %s\n",
                imageDimensionResult.toString().latin1());
        return 1;
    }

    const TQVariant imageSpacingResult = part.executeScript(
        "var spacedImage = document.createElement('img');"
        "spacedImage.hspace = 1e100;"
        "var hspaceHugeWrapped = spacedImage.hspace === 0 && "
        "spacedImage.getAttribute('hspace') === '0';"
        "spacedImage.hspace = 2147483648;"
        "var hspaceSignedLimitFallback = spacedImage.hspace === 0 && "
        "spacedImage.getAttribute('hspace') === '0';"
        "spacedImage.vspace = 4294967297;"
        "var vspaceModuloWrapped = spacedImage.vspace === 1 && "
        "spacedImage.getAttribute('vspace') === '1';"
        "spacedImage.hspace = 4294967295;"
        "var hspaceMaximumFallback = spacedImage.hspace === 0 && "
        "spacedImage.getAttribute('hspace') === '0';"
        "spacedImage.vspace = -1;"
        "var vspaceNegativeFallback = spacedImage.vspace === 0 && "
        "spacedImage.getAttribute('vspace') === '0';"
        "spacedImage.setAttribute('hspace', '2147483648');"
        "var hspaceGetterFallback = spacedImage.hspace === 0;"
        "spacedImage.setAttribute('vspace', '2147483648');"
        "var vspaceGetterFallback = spacedImage.vspace === 0;"
        "spacedImage.setAttribute('vspace', '2junk');"
        "var vspaceIntegerPrefix = spacedImage.vspace === 2;"
        "spacedImage.setAttribute('hspace', 'not-a-number');"
        "var hspaceInvalidFallback = spacedImage.hspace === 0;"
        "spacedImage.setAttribute('vspace', '999999999999999999999');"
        "var vspaceOverflowFallback = spacedImage.vspace === 0;"
        "spacedImage.setAttribute('vspace', '2junk');"
        "var spacingOrder = '';"
        "spacedImage.hspace = {valueOf: function() { spacingOrder += 'v'; return 3; }, "
        "toString: function() { spacingOrder += 's'; return '3'; }};"
        "var numberConversionFirst = spacingOrder === 'v';"
        "spacedImage.hspace = 5;"
        "var spacingError = {};"
        "var throwingSpacing = {valueOf: function() { throw spacingError; }};"
        "var spacingErrorPreserved = false;"
        "try { spacedImage.vspace = throwingSpacing; }"
        "catch (error) { spacingErrorPreserved = error === spacingError; }"
        "[hspaceHugeWrapped, hspaceSignedLimitFallback, vspaceModuloWrapped, "
        "hspaceMaximumFallback, "
        "vspaceNegativeFallback, hspaceGetterFallback, vspaceGetterFallback, "
        "vspaceIntegerPrefix, "
        "numberConversionFirst, spacingErrorPreserved, spacedImage.vspace === 2, "
        "hspaceInvalidFallback, vspaceOverflowFallback].join(',');");
    if (imageSpacingResult.toString() !=
        "true,true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "image spacing did not use unsigned conversion: %s\n",
                imageSpacingResult.toString().latin1());
        return 1;
    }

    const TQVariant objectSpacingResult = part.executeScript(
        "var spacedObject = document.createElement('object');"
        "spacedObject.hspace = 1e100;"
        "var objectHspaceWrapped = spacedObject.hspace === 0 && "
        "spacedObject.getAttribute('hspace') === '0';"
        "spacedObject.vspace = 4294967297;"
        "var objectVspaceWrapped = spacedObject.vspace === 1 && "
        "spacedObject.getAttribute('vspace') === '1';"
        "spacedObject.hspace = 4294967295;"
        "var objectHspaceFallback = spacedObject.hspace === 0 && "
        "spacedObject.getAttribute('hspace') === '0';"
        "spacedObject.vspace = -1;"
        "var objectVspaceFallback = spacedObject.vspace === 0 && "
        "spacedObject.getAttribute('vspace') === '0';"
        "spacedObject.setAttribute('hspace', '4294967295');"
        "var objectGetterFallback = spacedObject.hspace === 0;"
        "spacedObject.setAttribute('vspace', '2147483648');"
        "var objectVspaceGetterFallback = spacedObject.vspace === 0;"
        "spacedObject.setAttribute('hspace', 'invalid');"
        "var objectInvalidFallback = spacedObject.hspace === 0;"
        "[objectHspaceWrapped, objectVspaceWrapped, objectHspaceFallback, "
        "objectVspaceFallback, objectGetterFallback, "
        "objectVspaceGetterFallback, objectInvalidFallback].join(',');");
    if (objectSpacingResult.toString() != "true,true,true,true,true,true,true")
    {
        fprintf(stderr, "object spacing did not use unsigned conversion: %s\n",
                objectSpacingResult.toString().latin1());
        return 1;
    }

    const TQVariant rangeResult = part.executeScript(
        "var rangeText = document.createTextNode('abc');"
        "var range = document.createRange();"
        "range.setStart(rangeText, 1e100);"
        "range.setEnd(rangeText, 4294967297);"
        "var offsetsConverted = range.startOffset === 0 && range.endOffset === 1;"
        "var hugeModeWrapped = range.compareBoundaryPoints(1e100, range) === "
        "range.compareBoundaryPoints(0, range);"
        "var modeWrapped = range.compareBoundaryPoints(4294967299, range) === "
        "range.compareBoundaryPoints(3, range);"
        "var conversionError = {};"
        "var throwingOffset = {valueOf: function() { throw conversionError; }};"
        "var conversionErrorPreserved = false;"
        "try { range.setStart(rangeText, throwingOffset); }"
        "catch (error) { conversionErrorPreserved = error === conversionError; }"
        "range.setStart(rangeText, 1);"
        "var intMaxOffsetRejected = false;"
        "try { range.setStart(rangeText, 2147483648); }"
        "catch (error) { intMaxOffsetRejected = true; }"
        "var uintMaxOffsetRejected = false;"
        "try { range.setEnd(rangeText, 4294967295); }"
        "catch (error) { uintMaxOffsetRejected = true; }"
        "offsetsConverted && hugeModeWrapped && modeWrapped && "
        "conversionErrorPreserved && intMaxOffsetRejected && uintMaxOffsetRejected && "
        "range.startOffset === 1 && range.endOffset === 1;");
    if (rangeResult.toString() != "true")
    {
        fprintf(stderr, "Range offsets did not use safe integer conversion: %s\n",
                rangeResult.toString().latin1());
        return 1;
    }

    const TQVariant selectionExceptionResult = part.executeScript(
        "var input = document.getElementById('input');"
        "input.setSelectionRange(1, 3);"
        "var initialInputStart = input.selectionStart;"
        "var initialInputEnd = input.selectionEnd;"
        "var selectionError = {};"
        "var laterConversionRan = false;"
        "var abruptOrder = '';"
        "var badStart = {valueOf: function() { abruptOrder += 'v'; throw selectionError; }, "
        "toString: function() { abruptOrder += 's'; return '1'; }};"
        "var laterEnd = {valueOf: function() { laterConversionRan = true; return 4; }};"
        "var sameSelectionError = false;"
        "try { input.setSelectionRange(badStart, laterEnd); }"
        "catch (error) { sameSelectionError = error === selectionError; }"
        "var inputAfterMethodError = input.selectionStart === initialInputStart && "
        "input.selectionEnd === initialInputEnd;"
        "var propertyError = {};"
        "var propertyExceptionPreserved = false;"
        "try { input.selectionStart = {valueOf: function() { throw propertyError; }}; }"
        "catch (error) { propertyExceptionPreserved = error === propertyError; }"
        "var inputAfterValueThrow = input.selectionStart === initialInputStart && "
        "input.selectionEnd === initialInputEnd;"
        "var stringError = {};"
        "var stringExceptionPreserved = false;"
        "var caughtStringError = null;"
        "try { input.selectionEnd = {valueOf: function() { return {}; }, "
        "toString: function() { throw stringError; }}; }"
        "catch (error) { caughtStringError = error; "
        "stringExceptionPreserved = error === stringError; }"
        "var inputAfterStringThrow = input.selectionStart === initialInputStart && "
        "input.selectionEnd === initialInputEnd;"
        "var conversionOrder = '';"
        "input.selectionStart = {valueOf: function() { conversionOrder += 'v'; return 2; }, "
        "toString: function() { conversionOrder += 's'; return '2'; }};"
        "var textarea = document.getElementById('textarea');"
        "textarea.setSelectionRange(1, 3);"
        "var textareaError = {};"
        "var textareaExceptionPreserved = false;"
        "try { textarea.setSelectionRange({valueOf: function() { throw textareaError; }}, "
        "{valueOf: function() { laterConversionRan = true; return 4; }}); }"
        "catch (error) { textareaExceptionPreserved = error === textareaError; }"
        "[sameSelectionError, !laterConversionRan, inputAfterMethodError, "
        "propertyExceptionPreserved, inputAfterValueThrow, stringExceptionPreserved, "
        "inputAfterStringThrow, conversionOrder === 'v', abruptOrder === 'v', "
        "textareaExceptionPreserved, textarea.selectionStart === 1, "
        "textarea.selectionEnd === 3, caughtStringError === stringError].join(',');");
    if (selectionExceptionResult.toString() !=
        "true,true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "Selection conversion order/state is wrong: %s\n",
                selectionExceptionResult.toString().latin1());
        return 1;
    }


    const TQVariant tableRows = part.executeScript(
        "var table = document.getElementById('table');"
        "var insertedRow = table.insertRow(1e100);"
        "var rowInserted = table.rows.length === 3 && table.rows.item(0) === insertedRow;"
        "table.deleteRow(1e100);"
        "var tableRowsConverted = rowInserted && table.rows.length === 2 && "
        "table.rows.item(0).id === 'row';"
        "var section = document.getElementById('section');"
        "var insertedSectionRow = section.insertRow(4294967297);"
        "var sectionRowInserted = section.rows.length === 3 && "
        "section.rows.item(1) === insertedSectionRow;"
        "section.deleteRow(4294967297);"
        "var sectionRowsConverted = sectionRowInserted && section.rows.length === 2 && "
        "section.rows.item(0).id === 'row';"
        "var row = document.getElementById('row');"
        "var insertedCell = row.insertCell(1e100);"
        "var cellInserted = row.cells.length === 2 && row.cells.item(0) === insertedCell;"
        "row.deleteCell(1e100);"
        "tableRowsConverted && sectionRowsConverted && cellInserted && "
        "row.cells.length === 1 && row.cells.item(0).innerHTML === 'one';");
    if (tableRows.toString() != "true")
    {
        fprintf(stderr, "table indices did not apply ToInt32: %s\n",
                tableRows.toString().latin1());
        return 1;
    }

    const TQVariant tableExceptionMethods = part.executeScript(
        "var table = document.getElementById('table');"
        "var section = document.getElementById('section');"
        "var row = document.getElementById('row');"
        "var rowsBefore = table.rows.length;"
        "var sectionRowsBefore = section.rows.length;"
        "var cellsBefore = row.cells.length;"
        "var conversionError = {};"
        "var valueOfCalls = 0;"
        "var toStringCalls = 0;"
        "var throwingIndex = {valueOf: function() { valueOfCalls++; "
        "throw conversionError; }, toString: function() { toStringCalls++; return '0'; }};"
        "var tableInsertPreserved = false;"
        "try { table.insertRow(throwingIndex); }"
        "catch (error) { tableInsertPreserved = error === conversionError; }"
        "var tableDeletePreserved = false;"
        "try { table.deleteRow(throwingIndex); }"
        "catch (error) { tableDeletePreserved = error === conversionError; }"
        "var sectionInsertPreserved = false;"
        "try { section.insertRow(throwingIndex); }"
        "catch (error) { sectionInsertPreserved = error === conversionError; }"
        "var sectionDeletePreserved = false;"
        "try { section.deleteRow(throwingIndex); }"
        "catch (error) { sectionDeletePreserved = error === conversionError; }"
        "var cellInsertPreserved = false;"
        "try { row.insertCell(throwingIndex); }"
        "catch (error) { cellInsertPreserved = error === conversionError; }"
        "var cellDeletePreserved = false;"
        "try { row.deleteCell(throwingIndex); }"
        "catch (error) { cellDeletePreserved = error === conversionError; }"
        "tableInsertPreserved && tableDeletePreserved && sectionInsertPreserved && "
        "sectionDeletePreserved && cellInsertPreserved && cellDeletePreserved && "
        "valueOfCalls === 6 && toStringCalls === 0 && table.rows.length === rowsBefore && "
        "section.rows.length === sectionRowsBefore && row.cells.length === cellsBefore;");
    if (tableExceptionMethods.toString() != "true")
    {
        fprintf(stderr, "table operations continued after argument coercion threw: %s\n",
                tableExceptionMethods.toString().latin1());
        return 1;
    }

    const TQVariant reflectedTableValues = part.executeScript(
        "var cell = document.getElementById('cell');"
        "var colSpanRaw = cell.colSpan === 1000;"
        "var rowSpanRaw = cell.rowSpan === 65534;"
        "cell.colSpan = 1e100;"
        "var colSpanWrapped = cell.colSpan === 1;"
        "cell.rowSpan = 1e100;"
        "var rowSpanWrapped = cell.rowSpan === 0;"
        "cell.colSpan = 1001;"
        "var colSpanClamped = cell.colSpan === 1000;"
        "cell.rowSpan = 2147483648;"
        "var rowSpanIntOverflow = cell.rowSpan === 1 && cell.getAttribute('rowspan') === '1';"
        "cell.rowSpan = 4294967295;"
        "var rowSpanUintMax = cell.rowSpan === 1 && cell.getAttribute('rowspan') === '1';"
        "cell.rowSpan = -1;"
        "var rowSpanNegative = cell.rowSpan === 1 && cell.getAttribute('rowspan') === '1';"
        "var rowSpanError = {};"
        "var rowSpanExceptionPreserved = false;"
        "try { cell.rowSpan = {valueOf: function() { throw rowSpanError; }, "
        "toString: function() { return '9'; }}; }"
        "catch (error) { rowSpanExceptionPreserved = error === rowSpanError; }"
        "var rowSpanUnchangedAfterThrow = cell.rowSpan === 1 && "
        "cell.getAttribute('rowspan') === '1';"
        "var stringError = {};"
        "var rowSpanStringExceptionPreserved = false;"
        "try { cell.rowSpan = {valueOf: function() { return {}; }, "
        "toString: function() { throw stringError; }}; }"
        "catch (error) { rowSpanStringExceptionPreserved = error === stringError; }"
        "var rowSpanUnchangedAfterStringThrow = cell.rowSpan === 1 && "
        "cell.getAttribute('rowspan') === '1';"
        "var rowsBeforeThrow = table.rows.length;"
        "var tableError = {};"
        "var tableExceptionPreserved = false;"
        "try { table.insertRow({valueOf: function() { throw tableError; }, "
        "toString: function() { return '0'; }}); }"
        "catch (error) { tableExceptionPreserved = error === tableError; }"
        "cell.rowSpan = 65535;"
        "var rowSpanClamped = cell.rowSpan === 65534;"
        "var rowSpanAttributePreserved = cell.getAttribute('rowspan') === '65535';"
        "var column = document.getElementById('column');"
        "var defaultColumn = document.getElementById('defaultColumn');"
        "var columnRaw = column.span === 1000 && defaultColumn.span === 1;"
        "var columnAttributeBeforeThrow = column.getAttribute('span');"
        "var columnError = {};"
        "var columnExceptionPreserved = false;"
        "try { column.span = {valueOf: function() { throw columnError; }, "
        "toString: function() { return '9'; }}; }"
        "catch (error) { columnExceptionPreserved = error === columnError; }"
        "var columnUnchangedAfterThrow = column.getAttribute('span') === "
        "columnAttributeBeforeThrow;"
        "column.span = 1e100;"
        "var columnWrapped = column.span === 1;"
        "column.span = 1001;"
        "var columnClamped = column.span === 1000;"
        "var columnAttributePreserved = column.getAttribute('span') === '1001';"
        "column.span = 0;"
        "var rowSpanInfinity = (cell.rowSpan = Infinity, cell.rowSpan === 0 && "
        "cell.getAttribute('rowspan') === '0');"
        "cell.rowSpan = 65535;"
        "[colSpanRaw, rowSpanRaw, colSpanWrapped, rowSpanWrapped, colSpanClamped, "
        "rowSpanClamped, rowSpanIntOverflow, rowSpanUintMax, rowSpanNegative, "
        "rowSpanExceptionPreserved, rowSpanUnchangedAfterThrow, "
        "rowSpanStringExceptionPreserved, rowSpanUnchangedAfterStringThrow, "
        "rowSpanInfinity, rowSpanAttributePreserved, columnAttributePreserved, "
        "tableExceptionPreserved, table.rows.length === rowsBeforeThrow, columnRaw, "
        "columnExceptionPreserved, columnUnchangedAfterThrow, columnWrapped, "
        "columnClamped, column.span === 1].join(',');");
    if (reflectedTableValues.toString().contains("false"))
    {
        fprintf(stderr, "table span reflection failed: %s\n",
                reflectedTableValues.toString().latin1());
        return 1;
    }

    const TQVariant listValues = part.executeScript(
        "var ordered = document.getElementById('ordered');"
        "var item = document.getElementById('item');"
        "ordered.start = 4;"
        "item.value = 5;"
        "var listError = {};"
        "var listExceptionPreserved = false;"
        "try { ordered.start = {valueOf: function() { throw listError; }, "
        "toString: function() { return '9'; }}; }"
        "catch (error) { listExceptionPreserved = error === listError; }"
        "var listStatePreserved = ordered.start === 4;"
        "var itemError = {};"
        "var itemExceptionPreserved = false;"
        "try { item.value = {valueOf: function() { throw itemError; }, "
        "toString: function() { return '9'; }}; }"
        "catch (error) { itemExceptionPreserved = error === itemError; }"
        "var itemStatePreserved = item.value === 5;"
        "item.value = 1e100;"
        "ordered.start = 1e100;"
        "var wrappedListValues = item.value === 0 && ordered.start === 0;"
        "item.value = 2147483648;"
        "var itemSignedBoundary = item.value === -2147483648;"
        "ordered.start = 4294967295;"
        "var startSignedBoundary = ordered.start === -1;"
        "listExceptionPreserved && listStatePreserved && itemExceptionPreserved && "
        "itemStatePreserved && wrappedListValues && itemSignedBoundary && "
        "startSignedBoundary;");
    if (listValues.toString() != "true")
    {
        fprintf(stderr, "ordered-list indices did not apply ToInt32: %s\n",
                listValues.toString().latin1());
        return 1;
    }

    const TQVariant textareaDimensions = part.executeScript(
        "var textarea = document.getElementById('textarea');"
        "var defaults = textarea.cols === 20 && textarea.rows === 2;"
        "textarea.setAttribute('cols', '0');"
        "var zeroFallback = textarea.cols === 20;"
        "textarea.setAttribute('cols', '2147483648');"
        "var overflowFallback = textarea.cols === 20;"
        "textarea.cols = 1e100;"
        "var colsSetterFallback = textarea.cols === 20;"
        "textarea.setAttribute('rows', '0');"
        "var rowsZeroFallback = textarea.rows === 2;"
        "textarea.setAttribute('rows', '2147483648');"
        "var rowsOverflowFallback = textarea.rows === 2;"
        "textarea.rows = 4294967297;"
        "var rowsWrapped = textarea.rows === 1;"
        "textarea.rows = Infinity;"
        "textarea.cols = 25;"
        "var dimensionError = {};"
        "var dimensionErrorPreserved = false;"
        "try { textarea.cols = {valueOf: function() { throw dimensionError; }}; }"
        "catch (error) { dimensionErrorPreserved = error === dimensionError; }"
        "[defaults, zeroFallback, overflowFallback, colsSetterFallback, "
        "rowsZeroFallback, rowsOverflowFallback, rowsWrapped, textarea.rows, "
        "dimensionErrorPreserved, textarea.cols].join(',');");
    if (textareaDimensions.toString() != "true,true,true,true,true,true,true,2,true,25")
    {
        fprintf(stderr, "textarea dimensions did not follow reflected IDL rules: %s\n",
                textareaDimensions.toString().latin1());
        return 1;
    }

    const TQVariant selectSize = part.executeScript(
        "var select = document.getElementById('select');"
        "var defaultSize = select.size === 0;"
        "select.setAttribute('size', '-1');"
        "var negativeDefault = select.size === 0;"
        "select.setAttribute('size', '2junk');"
        "var parsedPrefix = select.size === 2;"
        "select.size = 1e100;"
        "var hugeInputFallback = select.size === 0;"
        "select.size = 4294967297;"
        "var wrapped = select.size === 1;"
        "select.size = 2147483648;"
        "defaultSize && negativeDefault && parsedPrefix && hugeInputFallback && "
        "wrapped && select.size === 0;");
    if (selectSize.toString() != "true")
    {
        fprintf(stderr, "select size did not follow reflected IDL rules: %s\n",
                selectSize.toString().latin1());
        return 1;
    }

    const TQVariant inputSize = part.executeScript(
        "var input = document.getElementById('input');"
        "var defaultSize = input.size === 20;"
        "input.setAttribute('size', '-1');"
        "var negativeDefault = input.size === 20;"
        "input.setAttribute('size', '2147483648');"
        "var overflowDefault = input.size === 20;"
        "input.setAttribute('size', '2junk');"
        "var parsedPrefix = input.size === 2;"
        "input.size = 2147483648;"
        "var setterOverflowDefault = input.size === 20;"
        "input.size = 4294967297;"
        "var wrapped = input.size === 1;"
        "var zeroRejected = false;"
        "try { input.size = 0; } catch (error) { zeroRejected = true; }"
        "var hugeToZeroRejected = false;"
        "try { input.size = 1e100; } catch (error) { hugeToZeroRejected = true; }"
        "input.size = 7;"
        "var sizeError = {};"
        "var sizeExceptionPreserved = false;"
        "try { input.size = {valueOf: function() { throw sizeError; }}; }"
        "catch (error) { sizeExceptionPreserved = error === sizeError; }"
        "defaultSize && negativeDefault && overflowDefault && parsedPrefix && "
        "setterOverflowDefault && wrapped && zeroRejected && hugeToZeroRejected && "
        "sizeExceptionPreserved && input.size === 7;");
    if (inputSize.toString() != "true")
    {
        fprintf(stderr, "input size did not follow reflected IDL rules: %s\n",
                inputSize.toString().latin1());
        return 1;
    }

    const TQVariant inputMaxLengthExceptions = part.executeScript(
        "var input = document.getElementById('input');"
        "input.maxLength = 5;"
        "var valueError = {};"
        "var toStringCalls = 0;"
        "var valueExceptionPreserved = false;"
        "try { input.maxLength = {valueOf: function() { throw valueError; }, "
        "toString: function() { toStringCalls++; return '9'; }}; }"
        "catch (error) { valueExceptionPreserved = error === valueError; }"
        "var valueStatePreserved = input.maxLength === 5;"
        "var stringError = {};"
        "var stringExceptionPreserved = false;"
        "try { input.maxLength = {valueOf: function() { return {}; }, "
        "toString: function() { throw stringError; }}; }"
        "catch (error) { stringExceptionPreserved = error === stringError; }"
        "var stringStatePreserved = input.maxLength === 5;"
        "[valueExceptionPreserved, toStringCalls === 0, valueStatePreserved, "
        "stringExceptionPreserved, stringStatePreserved].join(',');");
    if (inputMaxLengthExceptions.toString() != "true,true,true,true,true")
    {
        fprintf(stderr, "maxLength coercion changed state after an exception: %s\n",
                inputMaxLengthExceptions.toString().latin1());
        return 1;
    }

    const TQVariant selectLength = part.executeScript(
        "var select = document.getElementById('select');"
        "select.selectedIndex = 1;"
        "var selectedError = {};"
        "var selectedExceptionPreserved = false;"
        "try { select.selectedIndex = {valueOf: function() { throw selectedError; }}; }"
        "catch (error) { selectedExceptionPreserved = error === selectedError; }"
        "var selectedStatePreserved = select.selectedIndex === 1;"
        "var optionsError = {};"
        "var optionsExceptionPreserved = false;"
        "try { select.options.selectedIndex = {valueOf: function() { throw optionsError; }}; }"
        "catch (error) { optionsExceptionPreserved = error === optionsError; }"
        "var optionsStatePreserved = select.selectedIndex === 1;"
        "select.length = 1;"
        "var lengthCoercionOrder = '';"
        "select.length = {valueOf: function() { lengthCoercionOrder += 'v'; return 2; }, "
        "toString: function() { lengthCoercionOrder += 's'; return '2'; }};"
        "var lengthConvertedNumericallyFirst = lengthCoercionOrder === 'v';"
        "var conversions = 0;"
        "var lengthValue = {valueOf: function() { return ++conversions; }};"
        "select.length = lengthValue;"
        "var convertedOnce = conversions === 1 && select.length === 1;"
        "select.length = 1e100;"
        "var largeValueWrapped = select.length === 0;"
        "select.length = 2;"
        "select.length = 4294967297;"
        "var moduloValueWrapped = select.length === 1;"
        "var negativeRejected = false;"
        "try { select.length = -1; } catch (error) { negativeRejected = true; }"
        "var excessiveRejected = false;"
        "try { select.length = 10000; } catch (error) { excessiveRejected = true; }"
        "var conversionError = {};"
        "var throwingLengthValue = {valueOf: function() { throw conversionError; }};"
        "var conversionErrorPreserved = false;"
        "try { select.length = throwingLengthValue; }"
        "catch (error) { conversionErrorPreserved = error === conversionError; }"
        "selectedExceptionPreserved && selectedStatePreserved && "
        "optionsExceptionPreserved && optionsStatePreserved && "
        "lengthConvertedNumericallyFirst && "
        "convertedOnce && largeValueWrapped && moduloValueWrapped && "
        "negativeRejected && excessiveRejected && conversionErrorPreserved && "
        "select.length === 1;");
    if (selectLength.toString() != "true")
    {
        fprintf(stderr, "select length value was not converted exactly once: %s\n",
                selectLength.toString().latin1());
        return 1;
    }

    return 0;
}
