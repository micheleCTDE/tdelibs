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


    const TQVariant mouseEventResult = part.executeScript(
        "var event = document.createEvent('MouseEvents');"
        "var order = '';"
        "var type = {toString: function() { order += 't'; return 'click'; }};"
        "var detail = {valueOf: function() { order += 'd'; return 1e100; }};"
        "var screenX = {valueOf: function() { order += 'x'; return 4294967298; }};"
        "var button = {valueOf: function() { order += 'b'; return 65537; }};"
        "event.initMouseEvent(type, true, true, window, detail, screenX, 3, 4, 5, "
        "false, false, false, false, button, null);"
        "var referenceEvent = document.createEvent('MouseEvents');"
        "referenceEvent.initMouseEvent('click', true, true, window, 0, 2, 3, 4, -1, "
        "false, false, false, false, 1, null);"
        "event.initMouseEvent('click', true, true, window, 1e100, 4294967298, "
        "4294967299, 4294967300, 4294967295, false, false, false, false, 65537, null);"
        "var valuesConverted = order === 'tdxb' && event.type === 'click' && "
        "event.detail === 0 && event.screenX === 2 && event.screenY === 3 && "
        "event.clientX === 4 && event.clientY === -1 && "
        "event.button === referenceEvent.button;"
        "var conversionError = {};"
        "var throwingDetail = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { event.initMouseEvent('change', true, true, window, throwingDetail, "
        "0, 0, 0, 0, false, false, false, false, 0, null); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "[valuesConverted, event.type === 'click', event.detail === 0, "
        "event.screenX === 2, event.button === referenceEvent.button, "
        "errorPreserved, order].join(',');");
    if (mouseEventResult.toString() != "true,true,true,true,true,true,tdxb")
    {
        fprintf(stderr, "MouseEvent arguments did not use safe Web IDL conversions: %s\n",
                mouseEventResult.toString().latin1());
        return 1;
    }

    const TQVariant uiEventResult = part.executeScript(
        "var event = document.createEvent('UIEvents');"
        "var order = '';"
        "var type = {toString: function() { order += 't'; return 'focus'; }};"
        "var detail = {valueOf: function() { order += 'd'; return 4294967297; }};"
        "event.initUIEvent(type, true, true, window, detail);"
        "var converted = order === 'td' && event.type === 'focus' && event.detail === 1;"
        "var conversionError = {};"
        "var throwingDetail = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { event.initUIEvent('blur', true, true, window, throwingDetail); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "[converted, errorPreserved, event.type === 'focus', event.detail === 1].join(',');");
    if (uiEventResult.toString() != "true,true,true,true")
    {
        fprintf(stderr, "UIEvent arguments did not use safe Web IDL conversions: %s\n",
                uiEventResult.toString().latin1());
        return 1;
    }

    const TQVariant keyboardEventResult = part.executeScript(
        "var event = document.createEvent('KeyboardEvent');"
        "var order = '';"
        "var type = {toString: function() { order += 't'; return 'keydown'; }};"
        "var key = {toString: function() { order += 'i'; return 'A'; }};"
        "var location = {valueOf: function() { order += 'l'; return 4294967299; }};"
        "var modifiers = {toString: function() { order += 'm'; return 'Shift'; }};"
        "event.initKeyboardEvent(type, true, true, window, key, location, modifiers);"
        "var converted = order === 'tilm' && event.type === 'keydown' && "
        "event.keyLocation === 3;"
        "event.initKeyboardEvent('keyup', true, true, window, 'B', Infinity, '');"
        "var infinityConverted = event.keyLocation === 0;"
        "event.initKeyboardEvent('keyup', true, true, window, 'B', -1, '');"
        "var negativeWrapped = event.keyLocation === 4294967295;"
        "var conversionError = {};"
        "var throwingLocation = {valueOf: function() { order += 'x'; "
        "throw conversionError; }};"
        "var trailingModifiers = {toString: function() { order += 'z'; "
        "return 'Control'; }};"
        "var errorPreserved = false;"
        "try { event.initKeyboardEvent('keypress', true, true, window, 'C', "
        "throwingLocation, trailingModifiers); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "[converted, infinityConverted, negativeWrapped, errorPreserved, "
        "event.type === 'keyup', event.keyLocation === 4294967295, "
        "order === 'tilmx'].join(',');");
    if (keyboardEventResult.toString() != "true,true,true,true,true,true,true")
    {
        fprintf(stderr, "KeyboardEvent arguments did not use safe Web IDL conversions: %s\n",
                keyboardEventResult.toString().latin1());
        return 1;
    }

    const TQVariant mutationEventResult = part.executeScript(
        "var event = document.createEvent('MutationEvents');"
        "event.initMutationEvent('DOMAttrModified', true, true, document, "
        "'old', 'new', 'title', 3);"
        "var firstInitialization = event.attrName === 'title' && "
        "event.prevValue === 'old' && event.newValue === 'new' && "
        "event.attrChange === 3;"
        "event.initMutationEvent('DOMAttrModified', true, true, document, "
        "'previous', 'current', 'name', 2);"
        "firstInitialization && event.attrName === 'name' && "
        "event.prevValue === 'previous' && event.newValue === 'current' && "
        "event.attrChange === 2;");
    if (mutationEventResult.toString() != "true")
    {
        fprintf(stderr, "MutationEvent did not retain its string fields: %s\n",
                mutationEventResult.toString().latin1());
        return 1;
    }

    const TQVariant mutationEventConversionResult = part.executeScript(
        "var event = document.createEvent('MutationEvents');"
        "var order = '';"
        "var type = {toString: function() { order += 't'; return 'DOMAttrModified'; }};"
        "var previous = {toString: function() { order += 'p'; return 'old'; }};"
        "var next = {toString: function() { order += 'n'; return 'new'; }};"
        "var name = {toString: function() { order += 'a'; return 'title'; }};"
        "var change = {valueOf: function() { order += 'm'; return 1e100; }};"
        "event.initMutationEvent(type, true, true, document, previous, next, name, change);"
        "var converted = order === 'tpnam' && event.type === 'DOMAttrModified' && "
        "event.prevValue === 'old' && event.newValue === 'new' && "
        "event.attrName === 'title' && event.attrChange === 0;"
        "var conversionError = {};"
        "var throwingChange = {valueOf: function() { throw conversionError; }};"
        "var errorPreserved = false;"
        "try { event.initMutationEvent('DOMAttrModified', true, true, document, "
        "'before', 'after', 'title', throwingChange); }"
        "catch (error) { errorPreserved = error === conversionError; }"
        "[converted, errorPreserved, event.prevValue === 'old', "
        "event.newValue === 'new', event.attrChange === 0].join(',');");
    if (mutationEventConversionResult.toString() != "true,true,true,true,true")
    {
        fprintf(stderr, "MutationEvent arguments did not use safe Web IDL conversions: %s\n",
                mutationEventConversionResult.toString().latin1());
        return 1;
    }

    const TQVariant eventBoundaryResult = part.executeScript(
        "var mouse = document.createEvent('MouseEvents');"
        "mouse.initMouseEvent('click', true, true, window, -1.9, NaN, Infinity, "
        "2147483648, -2147483649, false, false, false, false, -1, null);"
        "var mouseValues = mouse.detail === -1 && mouse.screenX === 0 && "
        "mouse.screenY === 0 && mouse.clientX === -2147483648 && "
        "mouse.clientY === 2147483647 && mouse.button === 0;"
        "var ui = document.createEvent('UIEvents');"
        "ui.initUIEvent('focus', true, true, window, -2.9);"
        "var uiFraction = ui.detail === -2;"
        "ui.initUIEvent('focus', true, true, window, Infinity);"
        "var uiInfinity = ui.detail === 0;"
        "var keyboard = document.createEvent('KeyboardEvent');"
        "keyboard.initKeyboardEvent('keydown', true, true, window, 'A', 3.9, '');"
        "var keyFraction = keyboard.keyLocation === 3;"
        "keyboard.initKeyboardEvent('keydown', true, true, window, 'A', NaN, '');"
        "var keyNaN = keyboard.keyLocation === 0;"
        "var mutation = document.createEvent('MutationEvents');"
        "mutation.initMutationEvent('DOMAttrModified', true, true, document, '', '', '', 65537);"
        "var attrWrapped = mutation.attrChange === 1;"
        "mutation.initMutationEvent('DOMAttrModified', true, true, document, '', '', '', -1);"
        "[mouseValues, uiFraction, uiInfinity, keyFraction, keyNaN, attrWrapped, "
        "mutation.attrChange === 65535].join(',');");
    if (eventBoundaryResult.toString() != "true,true,true,true,true,true,true")
    {
        fprintf(stderr, "Event initializer integer boundaries were converted incorrectly: %s\n",
                eventBoundaryResult.toString().latin1());
        return 1;
    }

    const TQVariant eventStringExceptionResult = part.executeScript(
        "var mouse = document.createEvent('MouseEvents');"
        "mouse.initMouseEvent('click', true, true, window, 7, 1, 2, 3, 4, "
        "false, false, false, false, 0, null);"
        "var error = {};"
        "var laterCalls = 0;"
        "var throwingType = {toString: function() { throw error; }};"
        "var laterValue = {valueOf: function() { laterCalls++; return 9; }};"
        "var mouseErrorCaught = false;"
        "try { mouse.initMouseEvent(throwingType, true, true, window, laterValue, "
        "0, 0, 0, 0, false, false, false, false, 0, null); }"
        "catch (caught) { mouseErrorCaught = caught === error; }"
        "var mouseUnchanged = mouse.type === 'click' && mouse.detail === 7 && "
        "mouse.screenX === 1;"
        "var ui = document.createEvent('UIEvents');"
        "ui.initUIEvent('focus', true, true, window, 5);"
        "var numberError = {};"
        "var throwingNumberString = {valueOf: function() { return {}; }, "
        "toString: function() { throw numberError; }};"
        "var uiErrorCaught = false;"
        "try { ui.initUIEvent('blur', true, true, window, throwingNumberString); }"
        "catch (caught) { uiErrorCaught = caught === numberError; }"
        "var uiUnchanged = ui.type === 'focus' && ui.detail === 5;"
        "var keyboard = document.createEvent('KeyboardEvent');"
        "keyboard.initKeyboardEvent('keyup', true, true, window, 'A', 2, 'Shift');"
        "var keyError = {};"
        "var throwingKey = {toString: function() { throw keyError; }};"
        "var locationCalls = 0;"
        "var laterLocation = {valueOf: function() { locationCalls++; return 1; }};"
        "var keyErrorCaught = false;"
        "try { keyboard.initKeyboardEvent('keydown', true, true, window, "
        "throwingKey, laterLocation, 'Control'); }"
        "catch (caught) { keyErrorCaught = caught === keyError; }"
        "var keyUnchanged = keyboard.type === 'keyup' && keyboard.keyIdentifier === 'A' && "
        "keyboard.keyLocation === 2;"
        "var mutation = document.createEvent('MutationEvents');"
        "mutation.initMutationEvent('DOMAttrModified', true, true, document, "
        "'old', 'current', 'title', 1);"
        "var mutationError = {};"
        "var mutationLaterCalls = 0;"
        "var throwingPrevious = {toString: function() { throw mutationError; }};"
        "var laterMutationValue = {toString: function() { mutationLaterCalls++; return 'x'; }};"
        "var mutationErrorCaught = false;"
        "try { mutation.initMutationEvent('DOMAttrModified', true, true, document, "
        "throwingPrevious, laterMutationValue, 'name', 2); }"
        "catch (caught) { mutationErrorCaught = caught === mutationError; }"
        "var mutationUnchanged = mutation.prevValue === 'old' && "
        "mutation.newValue === 'current' && mutation.attrName === 'title' && "
        "mutation.attrChange === 1;"
        "var plain = document.createEvent('Events');"
        "plain.initEvent('ready', true, false);"
        "var eventError = {};"
        "var throwingEventType = {toString: function() { throw eventError; }};"
        "var eventErrorCaught = false;"
        "try { plain.initEvent(throwingEventType, false, true); }"
        "catch (caught) { eventErrorCaught = caught === eventError; }"
        "var plainUnchanged = plain.type === 'ready' && plain.bubbles && !plain.cancelable;"
        "var text = document.createEvent('TextEvent');"
        "text.initTextEvent('textInput', true, false, window, 'old');"
        "var textError = {};"
        "var textLaterCalls = 0;"
        "var throwingTextType = {toString: function() { throw textError; }};"
        "var laterTextData = {toString: function() { textLaterCalls++; return 'new'; }};"
        "var textErrorCaught = false;"
        "try { text.initTextEvent(throwingTextType, false, true, window, laterTextData); }"
        "catch (caught) { textErrorCaught = caught === textError; }"
        "var textUnchanged = text.type === 'textInput' && text.data === 'old';"
        "[mouseErrorCaught, laterCalls === 0, mouseUnchanged, uiErrorCaught, "
        "uiUnchanged, keyErrorCaught, locationCalls === 0, keyUnchanged, "
        "mutationErrorCaught, mutationLaterCalls === 0, mutationUnchanged, "
        "eventErrorCaught, plainUnchanged, textErrorCaught, textLaterCalls === 0, "
        "textUnchanged].join(',');");
    if (eventStringExceptionResult.toString() !=
        "true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "Event initializer continued after a string coercion exception: %s\n",
                eventStringExceptionResult.toString().latin1());
        return 1;
    }

    return 0;
}
