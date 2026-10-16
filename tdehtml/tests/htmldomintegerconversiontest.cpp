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
    part.write("<html><head><style id='sheet'>"
               "p { color: blue; width: 2px; font-family: serif, sans-serif; }"
               "@media screen { span { color: green; } }</style></head><body>"
               "<div id='first' style='color: blue; background-color: white'></div>"
               "<div id='second'></div>"
               "<input id='input' value='abcde'><textarea id='textarea'>abcde</textarea>"
               "</body></html>");
    part.end();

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
        "textareaStartZero, textareaEndZero].join(',');");

    if (result.toString() != "true,true,true,true,true,true,true,true,true,true,"
                              "true,true,true,true")
    {
        fprintf(stderr, "DOM unsigned long arguments did not use Web IDL conversion: %s\n",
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
        "var selectionError = {};"
        "var laterConversionRan = false;"
        "var abruptOrder = '';"
        "var badStart = {valueOf: function() { abruptOrder += 'v'; throw selectionError; }, "
        "toString: function() { abruptOrder += 's'; return '1'; }};"
        "var laterEnd = {valueOf: function() { laterConversionRan = true; return 4; }};"
        "var sameSelectionError = false;"
        "try { input.setSelectionRange(badStart, laterEnd); }"
        "catch (error) { sameSelectionError = error === selectionError; }"
        "var propertyError = {};"
        "var propertyExceptionPreserved = false;"
        "try { input.selectionStart = {valueOf: function() { throw propertyError; }}; }"
        "catch (error) { propertyExceptionPreserved = error === propertyError; }"
        "var stringError = {};"
        "var stringExceptionPreserved = false;"
        "var caughtStringError = null;"
        "try { input.selectionEnd = {valueOf: function() { return {}; }, "
        "toString: function() { throw stringError; }}; }"
        "catch (error) { caughtStringError = error; "
        "stringExceptionPreserved = error === stringError; }"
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
        "[sameSelectionError, laterConversionRan, propertyExceptionPreserved, "
        "stringExceptionPreserved, conversionOrder, textareaExceptionPreserved, "
        "textarea.selectionStart, textarea.selectionEnd, input.selectionStart, "
        "input.selectionEnd, caughtStringError === stringError, abruptOrder].join(',');");
    if (selectionExceptionResult.toString() != "true,false,true,true,v,true,1,3,2,2,true,v")
    {
        fprintf(stderr, "Selection conversion order/state is wrong: %s\n",
                selectionExceptionResult.toString().latin1());
        return 1;
    }


    const TQVariant cssFloatConversionResult = part.executeScript(
        "var primitive = document.styleSheets.item(0).cssRules.item(0).style"
        ".getPropertyCSSValue('width');"
        "var initial = primitive.getFloatValue(5);"
        "function rejectsFloat(value) {"
        "  try { primitive.setFloatValue(5, value); }"
        "  catch (error) { return error instanceof TypeError; }"
        "  return false;"
        "}"
        "var nanRejected = rejectsFloat(NaN);"
        "var infinityRejected = rejectsFloat(Infinity);"
        "var finiteOverflowRejected = rejectsFloat(1e100);"
        "var unchanged = primitive.getFloatValue(5) === initial;"
        "var roundedFiniteAccepted = false;"
        "try { primitive.setFloatValue(5, 3.4028235e38);"
        "  roundedFiniteAccepted = primitive.getFloatValue(5) === "
        "      3.4028234663852886e38;"
        "} catch (error) {}"
        "primitive.setFloatValue(5, initial);"
        "[nanRejected, infinityRejected, finiteOverflowRejected, unchanged, "
        "roundedFiniteAccepted].join(',');");
    if (cssFloatConversionResult.toString() != "true,true,true,true,true")
    {
        fprintf(stderr, "CSS float arguments were not converted safely: %s\n",
                cssFloatConversionResult.toString().latin1());
        return 1;
    }

    const TQVariant cssAbruptConversionResult = part.executeScript(
        "var sheet = document.styleSheets.item(0);"
        "var media = sheet.cssRules.item(1);"
        "var initialSheetRuleCount = sheet.cssRules.length;"
        "var initialMediaRuleCount = media.cssRules.length;"
        "var insertError = {};"
        "var indexCalls = 0;"
        "var throwingRule = {toString: function() { throw insertError; }};"
        "var index = {valueOf: function() { indexCalls++; return 0; }};"
        "var insertErrorPreserved = false;"
        "try { sheet.insertRule(throwingRule, index); }"
        "catch (error) { insertErrorPreserved = error === insertError; }"
        "var mediaError = {};"
        "var mediaErrorPreserved = false;"
        "try { media.insertRule({toString: function() { throw mediaError; }}, index); }"
        "catch (error) { mediaErrorPreserved = error === mediaError; }"
        "var valueError = {};"
        "var valueErrorPreserved = false;"
        "var primitive = sheet.cssRules.item(0).style.getPropertyCSSValue('width');"
        "try { primitive.setStringValue(19, {toString: function() { throw valueError; }}); }"
        "catch (error) { valueErrorPreserved = error === valueError; }"
        "[insertErrorPreserved, mediaErrorPreserved, indexCalls === 0, "
        "sheet.cssRules.length === initialSheetRuleCount, "
        "media.cssRules.length === initialMediaRuleCount, "
        "valueErrorPreserved, primitive.getFloatValue(5) === 2].join(',');");
    if (cssAbruptConversionResult.toString() != "true,true,true,true,true,true,true")
    {
        fprintf(stderr, "CSS conversion continued after an exception: %s\n",
                cssAbruptConversionResult.toString().latin1());
        return 1;
    }

    const TQVariant cssPropertyResult = part.executeScript(
        "var style = document.getElementById('first').style;"
        "style.item(1e100) === style.item(0) && "
        "style.item(Infinity) === style.item(0) && "
        "style.item(NaN) === style.item(0);");
    if (cssPropertyResult.toString() != "true")
    {
        fprintf(stderr, "CSS property indices did not use safe unsigned conversion: %s\n",
                cssPropertyResult.toString().latin1());
        return 1;
    }

    const TQVariant cssRuleResult = part.executeScript(
        "var sheet = document.styleSheets.item(0);"
        "var wrappedSheet = document.styleSheets.item(1e100);"
        "var sheetListIndexWrapped = wrappedSheet.cssRules.length === 2 && "
        "document.styleSheets.item(Infinity) === sheet;"
        "var firstRule = sheet.cssRules.item(1e100);"
        "var listIndexWrapped = firstRule.type === 1 && "
        "sheet.cssRules.item(Infinity) === sheet.cssRules.item(0);"
        "var conversionError = {};"
        "var throwingIndex = {valueOf: function() { throw conversionError; }};"
        "var sheetListErrorPreserved = false;"
        "try { document.styleSheets.item(throwingIndex); }"
        "catch (error) { sheetListErrorPreserved = error === conversionError; }"
        "var conversionErrorPreserved = false;"
        "try { sheet.cssRules.item(throwingIndex); }"
        "catch (error) { conversionErrorPreserved = error === conversionError; }"
        "var conversions = 0;"
        "var rule = {toString: function() { conversions++; return 'div { color: red; }'; }};"
        "sheet.insertRule(rule, 1e100);"
        "var inserted = conversions === 1 && sheet.cssRules.length === 3;"
        "sheet.deleteRule(4294967296);"
        "var media = sheet.cssRules.item(1);"
        "var initialMediaRules = media.cssRules.length;"
        "var mediaList = media.media;"
        "var firstMedium = mediaList.item(0);"
        "var mediaListIndexWrapped = firstMedium !== null && "
        "firstMedium === mediaList.item(1e100) && "
        "firstMedium === mediaList.item(NaN);"
        "media.insertRule('div { color: red; }', 1e100);"
        "var mediaInserted = media.cssRules.length === initialMediaRules + 1;"
        "media.deleteRule(4294967296);"
        "sheetListIndexWrapped && listIndexWrapped && sheetListErrorPreserved && "
        "conversionErrorPreserved && inserted && "
        "sheet.cssRules.length === 2 && mediaListIndexWrapped && mediaInserted && "
        "media.cssRules.length === initialMediaRules;");
    if (cssRuleResult.toString() != "true")
    {
        fprintf(stderr, "CSS rule indices did not use safe unsigned conversion: %s\n",
                cssRuleResult.toString().latin1());
        return 1;
    }

    const TQVariant legacyCssRuleResult = part.executeScript(
        "var sheet = document.styleSheets.item(0);"
        "var conversions = '';"
        "var selector = {toString: function() { conversions += 's'; return 'em'; }};"
        "var declarations = {toString: function() { conversions += 'd'; "
        "return 'color: orange'; }};"
        "var index = {valueOf: function() { conversions += 'i'; return 1e100; }};"
        "sheet.addRule(selector, declarations, index);"
        "var addRuleConverted = conversions === 'sdi' && sheet.cssRules.length === 3 && "
        "sheet.cssRules.item(0).selectorText === 'em';"
        "sheet.removeRule(4294967296);"
        "var removeRuleWrapped = sheet.cssRules.length === 2;"
        "var conversionError = {};"
        "var throwingIndex = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { sheet.removeRule(throwingIndex); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "var styleConverted = false;"
        "var throwingSelector = {toString: function() { throw conversionError; }};"
        "var unconvertedStyle = {toString: function() { styleConverted = true; return ''; }};"
        "var addRuleErrorCaught = false;"
        "try { sheet.addRule(throwingSelector, unconvertedStyle, 0); }"
        "catch (error) { addRuleErrorCaught = true; }"
        "[addRuleConverted, removeRuleWrapped, errorPreserved, "
        "addRuleErrorCaught, !styleConverted, sheet.cssRules.length === 2].join(',');");
    if (legacyCssRuleResult.toString() != "true,true,true,true,true,true")
    {
        fprintf(stderr, "legacy CSS rule indices did not use safe conversion: %s\n",
                legacyCssRuleResult.toString().latin1());
        return 1;
    }

    const TQVariant cssValueListResult = part.executeScript(
        "var values = document.styleSheets.item(0).cssRules.item(0).style"
        ".getPropertyCSSValue('font-family');"
        "var wrappedIndex = values.length > 1 && "
        "values.item(1e100).cssText === values.item(0).cssText && "
        "values.item(Infinity).cssText === values.item(0).cssText;"
        "var conversionError = {};"
        "var throwingIndex = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { values.item(throwingIndex); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "wrappedIndex && errorPreserved;");
    if (cssValueListResult.toString() != "true")
    {
        fprintf(stderr, "CSS value-list indices did not use safe conversion: %s\n",
                cssValueListResult.toString().latin1());
        return 1;
    }

    const TQVariant cssPrimitiveResult = part.executeScript(
        "var primitive = document.styleSheets.item(0).cssRules.item(0).style"
        ".getPropertyCSSValue('width');"
        "var exceptionRaised = false;"
        "try { primitive.getFloatValue(1e100); }"
        "catch (error) { exceptionRaised = true; }"
        "var wrappedUnit = primitive.getFloatValue(65541) === 2;"
        "var order = '';"
        "var unit = {valueOf: function() { order += 'u'; return 5; }};"
        "var number = {valueOf: function() { order += 'n'; return 7; }};"
        "primitive.setFloatValue(unit, number);"
        "var setFloatOrder = order === 'un' && primitive.getFloatValue(5) === 7;"
        "var stringType = {valueOf: function() { order += 't'; return 1e100; }};"
        "var stringValue = {toString: function() { order += 's'; return 'value'; }};"
        "var stringException = false;"
        "try { primitive.setStringValue(stringType, stringValue); }"
        "catch (error) { stringException = true; }"
        "exceptionRaised && wrappedUnit && setFloatOrder && stringException && "
        "order === 'unts';");
    if (cssPrimitiveResult.toString() != "true")
    {
        fprintf(stderr, "CSS primitive unit conversion did not raise an exception: %s\n",
                cssPrimitiveResult.toString().latin1());
        return 1;
    }

    return 0;
}
