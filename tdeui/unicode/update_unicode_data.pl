#!/bin/env perl
#
# Copyright © 2026 Trinity Desktop Project <https://www.trinitydesktop.org/>
#
# This Perl script fetches the NamesList.txt file from the latest Unicode data
# distribution, processes it and generates the `tdeunicodedata_categories.cpp`
# file included by libtdecore's TDEUnicodeData for its category dock.
#
# Licensed under the terms of the GNU General Public License version 2 or later.
#
# This file is part of KCharSelect.
#

use strict;
use warnings;
use File::Fetch;

my $src = "NamesList.txt";
my $out = "tdeunicodedata_categories.cpp";

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

print "Downloading latest Unicode data...\n";

my $uri = "https://www.unicode.org/Public/UCD/latest/ucd/$src";
my $ff = File::Fetch->new(uri => $uri);
$ff->fetch() or die $ff->error;

my $timestamp = localtime();

print "Data downloaded to $src\n";

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

open my $srcfile, '<', $src or die $!;

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

my $document_name = "The Unicode Standard";

my @categories;

# See RMK-0002 below
my %id_counter;

# See RMK-0003 below
my $subcategory = undef;

print "Processing Unicode data...\n";

while (<$srcfile>)
{
    chomp;
    my @cols = split "\t";

    if ($cols[0] eq "@@@")
    {
        $document_name = $cols[1];
    }

    elsif ($cols[0] eq "@@") # category
    {
        my $uc   = $cols[1];
        my $name = $cols[2];
        $name =~ s/.*\((.*)\)/$1/;

        # -- RMK-0001 ----------------------------------------------------------
        # The id value is used below to produce a valid C++ name for the data
        # structures holding the children of a category. The id is deduced from
        # the category name, with some illegal chracters removed and a counter
        # optionally appended to prevent multiple redefinitions of the same
        # subcategory name (see RMK-0002 below).
        my $id = $name;
        $id =~ tr/ -//ds;

        if (defined($id_counter{$id}))
        {
            # -- RMK-0002 ------------------------------------------------------
            # We are here, so this means that there are at least 2 elements
            # with the same name. This is currently the case with "Unassigned"
            # subcategories. This means that we need to append the counter
            # value to all the subcategories which would otherwise be sharing
            # the same id and result in FTBFS. Apart from appending the counter
            # value to all subsequent subcategories, we also append the "1"
            # value to the first instance of this name which we have stored
            # beforehand (see below).
            my $first = $id_counter{$id}[1];
            if (defined($first))
            {
                # $first is defined, and
                print("Applying value counter for subcategory: " . $categories[$first][2] . "\n");
                $categories[$first][1] .= "1";
                $id_counter{$id}[1] = undef;
            }
            ++$id_counter{$id}[0];
            $id .= $id_counter{$id}[0];
        }
        else
        {
            # We store the index of the first instance for future reference,
            # in case we want to retroactively add a counter value (see
            # RMK-0002 above).
            $id_counter{$id} = [1, 0+@categories];
        }

        push @categories, [$uc, $name, $id, []];
    }

    elsif ($cols[0] eq "@") # subcategory
    {
        # -- RMK-0003 ----------------------------------------------------------
        # Since we don't have a codepoint as part of a subcategory definition,
        # we store the subcategory name in a variable and delay writing until
        # the first actual codepoint is encountered (see below).
        $subcategory = $cols[2];
    }

    elsif ($cols[0] =~ m/[0-9A-F]{4}/)
    {
        # Found code point, write the subcategory (see RMK-0003 above)
        if ($subcategory)
        {
            my $uc = $cols[0];
            push @{$categories[-1][3]}, [$uc, $subcategory];
            undef $subcategory;
        }
    }
}

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

close $srcfile;
open my $outfile, '>', $out or die $!;

print "Generating CPP code...\n";

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

# Write header
print $outfile <<"END";
// This is a data structure which contains all Unicode blocks/categories as defined by ${document_name}
// Downloaded and adapted from ${uri}
// --
// THIS FILE WAS AUTOMATICALLY GENERATED.
// Update this file using the `update_unicode_data.pl` script.

#include "tdeunicodedata.h"

#include <tdelocale.h>

// Category/subcategory arrays are sorted by codepoint so they can be
// searched with std::lower_bound/std::upper_bound. Each array is a
// plain array (no sentinel); its size is embedded in the parent
// Category struct (subcategories_size) or in categories_size.
//
// Names are wrapped in I18N_NOOP() to tag them for translation
// extraction; the actual translation is performed at the call site
// with i18n(name).

END

# Generate subcategory structs
foreach my $category (@categories)
{
    my $category_id   = @{$category}[2];
    my @subcategories = @{@{$category}[3]};

    print $outfile qq!\nstatic const TDEUnicodeData::Subcategory ${category_id}[] = {\n!;

    for my $subcategory (@subcategories)
    {
        my $uc   = sprintf "%04s", @{$subcategory}[0];
        my $name = @{$subcategory}[1];

        print $outfile qq!\t{ 0x${uc},\tI18N_NOOP("${name}") },\n!;
    }
    print $outfile qq!};\n!;
}

# Generate category structs
print $outfile qq!\nconstexpr TDEUnicodeData::Category categories[] = {\n!;
foreach my $category (@categories)
{
    my $uc   = sprintf "%04s", @{$category}[0];
    my $name = @{$category}[1];
    my $id   = @{$category}[2];

    print $outfile qq!\t{ 0x${uc},\tI18N_NOOP("${name}"),\t${id},\tsizeof(${id}) / sizeof(*${id}) },\n!;
}
print $outfile qq!};\n!;

print $outfile qq!\nconstexpr size_t categories_size = sizeof(categories) / sizeof(*categories);\n!;

# Write footer
print $outfile <<"END";

// Generated on ${timestamp}
END

# -*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

close $outfile;
unlink $src;

print "Generated file $out\n";
