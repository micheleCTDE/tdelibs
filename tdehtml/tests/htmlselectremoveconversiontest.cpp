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
    TDECmdLineArgs::init(argc, argv, "tdehtmlselectremoveconversiontest", 0, 0, 0, 0);
    TDEApplication app;
    TDEHTMLPart part;
    part.setJScriptEnabled(true);
    part.begin(KURL("about:blank"));
    part.write("<html><body><select id='s'><option>a</option><option>b</option>"
               "<option>c</option></select></body></html>");
    part.end();

    const TQVariant result = part.executeScript(
        "var s = document.getElementById('s');"
        "var valueOfError = {};"
        "var caughtValueOf = false;"
        "try { s.remove({valueOf: function() { throw valueOfError; }}); }"
        "catch (error) { caughtValueOf = error === valueOfError; }"
        "var unchangedAfterValueOf = s.options.length == 3 &&"
        "    s.options[0].text == 'a' && s.options[1].text == 'b' &&"
        "    s.options[2].text == 'c';"
        "var toStringError = {};"
        "var caughtToString = false;"
        "try { s.remove({valueOf: function() { return {}; },"
        "    toString: function() { throw toStringError; }}); }"
        "catch (error) { caughtToString = error === toStringError; }"
        "var unchangedAfterToString = s.options.length == 3 &&"
        "    s.options[0].text == 'a' && s.options[1].text == 'b' &&"
        "    s.options[2].text == 'c';"
        "caughtValueOf + ',' + unchangedAfterValueOf + ',' +"
        "caughtToString + ',' + unchangedAfterToString;");

    if (result.toString() != "true,true,true,true")
    {
        fprintf(stderr, "HTMLSelectElement.remove exception checks failed: %s\n",
                result.toString().latin1());
        return 1;
    }

    const TQVariant conversionResult = part.executeScript(
        "s.remove(Infinity);"
        "var nonFinite = s.options.length == 2 && s.options[0].text == 'b';"
        "s.remove(4294967297);"
        "var wrapped = s.options.length == 1 && s.options[0].text == 'b';"
        "s.remove(NaN);"
        "nonFinite && wrapped && s.options.length == 0;");

    if (!conversionResult.toBool())
    {
        fprintf(stderr, "HTMLSelectElement.remove did not apply Web IDL long conversion\n");
        return 1;
    }

    return 0;
}
