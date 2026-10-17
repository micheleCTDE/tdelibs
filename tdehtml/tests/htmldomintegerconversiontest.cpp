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
               "<table id='table'><colgroup><col id='column' span='2147483648'>"
               "<col id='defaultColumn'></colgroup><tbody id='section'>"
               "<tr id='row'><td id='cell' colspan='2147483648' "
               "rowspan='999999999999999999999999999'>one</td></tr>"
               "<tr><td>two</td></tr></tbody></table>"
               "<table id='insertionTable'><tbody id='insertionSection'>"
               "<tr id='insertionRow'><td>A</td><td>B</td></tr>"
               "<tr id='insertionSecondRow'><td>C</td></tr>"
               "</tbody></table>"
               "<ol id='ordered'><li id='item'>one</li></ol>"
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

    const TQVariant optionalTableIndices = part.executeScript(
        "var optionalTable = document.getElementById('insertionTable');"
        "var optionalSection = document.getElementById('insertionSection');"
        "var optionalRow = document.getElementById('insertionRow');"
        "var omittedRow = optionalTable.insertRow();"
        "var omittedTableAppends = optionalTable.rows.length === 3 && "
        "optionalTable.rows.item(2) === omittedRow;"
        "var undefinedRow = optionalTable.insertRow(undefined);"
        "var undefinedTableAppends = optionalTable.rows.length === 4 && "
        "optionalTable.rows.item(3) === undefinedRow;"
        "var negativeOneRow = optionalTable.insertRow(-1);"
        "var negativeOneAppends = optionalTable.rows.item(4) === negativeOneRow;"
        "var indexedRow = optionalTable.insertRow(1);"
        "var validIndexInserts = optionalTable.rows.item(1) === indexedRow;"
        "var omittedSectionRow = optionalSection.insertRow();"
        "var omittedSectionAppends = optionalSection.rows.item("
        "optionalSection.rows.length - 1) === omittedSectionRow;"
        "var undefinedSectionRow = optionalSection.insertRow(undefined);"
        "var undefinedSectionAppends = optionalSection.rows.item("
        "optionalSection.rows.length - 1) === undefinedSectionRow;"
        "var omittedCell = optionalRow.insertCell();"
        "var omittedCellAppends = optionalRow.cells.item(2) === omittedCell;"
        "var undefinedCell = optionalRow.insertCell(undefined);"
        "var undefinedCellAppends = optionalRow.cells.item(3) === undefinedCell;"
        "var negativeOneCell = optionalRow.insertCell(-1);"
        "var negativeOneCellAppends = optionalRow.cells.item(4) === negativeOneCell;"
        "var indexedCell = optionalRow.insertCell(1);"
        "var validCellIndexInserts = optionalRow.cells.item(1) === indexedCell;"
        "[omittedTableAppends, undefinedTableAppends, negativeOneAppends, "
        "validIndexInserts, omittedSectionAppends, undefinedSectionAppends, "
        "omittedCellAppends, undefinedCellAppends, negativeOneCellAppends, "
        "validCellIndexInserts].join(',');");
    if (optionalTableIndices.toString() !=
        "true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "optional table insertion indices did not default to -1: %s\n",
                optionalTableIndices.toString().latin1());
        return 1;
    }

    const TQVariant tableInsertionBoundaries = part.executeScript(
        "var table = document.getElementById('insertionTable');"
        "var section = document.getElementById('insertionSection');"
        "var row = document.getElementById('insertionRow');"
        "var nanRow = table.insertRow(NaN);"
        "var nanRowAtZero = table.rows.item(0) === nanRow;"
        "var infinityRow = table.insertRow(Infinity);"
        "var infinityRowAtZero = table.rows.item(0) === infinityRow;"
        "var fractionalRow = table.insertRow(1.9);"
        "var fractionalRowAtOne = table.rows.item(1) === fractionalRow;"
        "var wrappedNegativeRow = table.insertRow(4294967295);"
        "var wrappedNegativeAppends = table.rows.item(table.rows.length - 1) === "
        "wrappedNegativeRow;"
        "var rowsBeforeSignedBoundary = table.rows.length;"
        "var signedBoundaryRejected = false;"
        "try { table.insertRow(2147483648); }"
        "catch (error) { signedBoundaryRejected = true; }"
        "var tableStateUnchanged = table.rows.length === rowsBeforeSignedBoundary;"
        "var nanCell = row.insertCell(NaN);"
        "var nanCellAtZero = row.cells.item(0) === nanCell;"
        "var infinityCell = row.insertCell(Infinity);"
        "var infinityCellAtZero = row.cells.item(0) === infinityCell;"
        "var fractionalCell = row.insertCell(1.9);"
        "var fractionalCellAtOne = row.cells.item(1) === fractionalCell;"
        "var wrappedNegativeCell = row.insertCell(4294967295);"
        "var wrappedNegativeCellAppends = row.cells.item(row.cells.length - 1) === "
        "wrappedNegativeCell;"
        "var cellsBeforeSignedBoundary = row.cells.length;"
        "var cellSignedBoundaryRejected = false;"
        "try { row.insertCell(2147483648); }"
        "catch (error) { cellSignedBoundaryRejected = true; }"
        "[nanRowAtZero, infinityRowAtZero, fractionalRowAtOne, "
        "wrappedNegativeAppends, signedBoundaryRejected, tableStateUnchanged, "
        "nanCellAtZero, infinityCellAtZero, fractionalCellAtOne, "
        "wrappedNegativeCellAppends, cellSignedBoundaryRejected, "
        "row.cells.length === cellsBeforeSignedBoundary, "
        "section.rows.length === table.rows.length].join(',');");
    if (tableInsertionBoundaries.toString() !=
        "true,true,true,true,true,true,true,true,true,true,true,true,true")
    {
        fprintf(stderr, "table insertion integer boundaries failed: %s\n",
                tableInsertionBoundaries.toString().latin1());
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
        "var stringConversionError = {};"
        "var valueOfCalls = 0;"
        "var toStringCalls = 0;"
        "var stringValueOfCalls = 0;"
        "var stringToStringCalls = 0;"
        "var throwingIndex = {valueOf: function() { valueOfCalls++; "
        "throw conversionError; }, toString: function() { toStringCalls++; return '0'; }};"
        "var throwingStringIndex = {valueOf: function() { stringValueOfCalls++; "
        "return {}; }, toString: function() { stringToStringCalls++; "
        "throw stringConversionError; }};"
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
        "var tableStringInsertPreserved = false;"
        "try { table.insertRow(throwingStringIndex); }"
        "catch (error) { tableStringInsertPreserved = error === stringConversionError; }"
        "var sectionStringInsertPreserved = false;"
        "try { section.insertRow(throwingStringIndex); }"
        "catch (error) { sectionStringInsertPreserved = error === stringConversionError; }"
        "var cellStringInsertPreserved = false;"
        "try { row.insertCell(throwingStringIndex); }"
        "catch (error) { cellStringInsertPreserved = error === stringConversionError; }"
        "var cellDeletePreserved = false;"
        "try { row.deleteCell(throwingIndex); }"
        "catch (error) { cellDeletePreserved = error === conversionError; }"
        "tableInsertPreserved && tableDeletePreserved && sectionInsertPreserved && "
        "sectionDeletePreserved && cellInsertPreserved && cellDeletePreserved && "
        "tableStringInsertPreserved && sectionStringInsertPreserved && "
        "cellStringInsertPreserved && "
        "valueOfCalls === 6 && toStringCalls === 0 && table.rows.length === rowsBefore && "
        "stringValueOfCalls === 3 && stringToStringCalls === 3 && "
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

    return 0;
}
