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


    return 0;
}
