/*
 *  This file is part of the Trinity Desktop Environment
 *  Copyright (c) 2026 Trinity Desktop Project
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License version 2 as published by the Free Software Foundation.
 */

#include "kmmanager.h"
#include "kmprinter.h"
#include "kmvirtualmanager.h"

#include <cups/cups.h>
#include <tdeinstance.h>
#include <tqfile.h>
#include <tqtextstream.h>

#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

class TestEnvironment
{
public:
	TestEnvironment()
		: m_valid(false)
	{
		m_root[0] = '\0';
		const char *base = getenv("TMPDIR");
		if (!base || !*base)
			base = "/tmp";
		snprintf(m_root, sizeof(m_root), "%s/kmvirtualmanagertest-XXXXXX", base);
		if (!mkdtemp(m_root))
			return;

		char home[PATH_MAX];
		char tdehome[PATH_MAX];
		char temp[PATH_MAX];
		char config[PATH_MAX];
		char cache[PATH_MAX];
		snprintf(home, sizeof(home), "%s/home", m_root);
		snprintf(tdehome, sizeof(tdehome), "%s/tdehome", m_root);
		snprintf(temp, sizeof(temp), "%s/tmp", m_root);
		snprintf(config, sizeof(config), "%s/xdg-config", m_root);
		snprintf(cache, sizeof(cache), "%s/xdg-cache", m_root);
		if (mkdir(home, 0700) || mkdir(tdehome, 0700) || mkdir(temp, 0700)
			|| mkdir(config, 0700) || mkdir(cache, 0700)
			|| setenv("HOME", home, 1) || setenv("TDEHOME", tdehome, 1)
			|| setenv("TMPDIR", temp, 1) || setenv("XDG_CONFIG_HOME", config, 1)
			|| setenv("XDG_CACHE_HOME", cache, 1))
			return;
		m_valid = true;
	}

	~TestEnvironment()
	{
		if (m_root[0])
			removeTree(m_root);
	}

	bool valid() const { return m_valid; }
	const char *path() const { return m_root; }

private:
	static void removeTree(const char *path)
	{
		struct stat info;
		if (lstat(path, &info))
			return;
		if (!S_ISDIR(info.st_mode))
		{
			unlink(path);
			return;
		}
		DIR *dir = opendir(path);
		if (!dir)
			return;
		struct dirent *entry;
		while ((entry = readdir(dir)) != nullptr)
		{
			if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, ".."))
				continue;
			char child[PATH_MAX];
			snprintf(child, sizeof(child), "%s/%s", path, entry->d_name);
			removeTree(child);
		}
		closedir(dir);
		rmdir(path);
	}

	char m_root[PATH_MAX];
	bool m_valid;
};

class TestKMManager : public KMManager
{
public:
	void addTestPrinter(KMPrinter *printer)
	{
		m_printers.append(printer);
	}

	void addRealPrinter(const char *name)
	{
		KMPrinter *printer = new KMPrinter;
		printer->setName(name);
		printer->setType(KMPrinter::Printer);
		m_printers.append(printer);
	}
};

class TestKMVirtualManager : public KMVirtualManager
{
public:
	TestKMVirtualManager(KMManager *manager)
		: KMVirtualManager(manager)
	{
	}

	void save(const TQString& filename) { saveFile(filename); }
	void load(const TQString& filename) { loadFile(filename); }
};

static void reportFailure(const char *message, const TQString& path = TQString::null)
{
	fprintf(stderr, "kmvirtualmanagertest: %s", message);
	if (!path.isEmpty())
		fprintf(stderr, " [%s]", path.local8Bit().data());
	fprintf(stderr, "\n");
}

static bool writeFile(const TQString& path, const char *contents)
{
	TQFile file(path);
	if (!file.open(IO_WriteOnly))
	{
		reportFailure("could not create fixture", path);
		return false;
	}
	TQTextStream stream(&file);
	stream << contents;
	file.close();
	return true;
}

static bool checkOptions(const char *line, const char *expectedFilters,
			 const char *expectedColor, const char *expectedStaple)
{
	int count = 0;
	cups_option_t *options = nullptr;
	const char *optionText = strchr(line, ' ');
	if (!optionText)
		return false;
	++optionText;
	count = cupsParseOptions(optionText, 0, &options);
	const char *filters = cupsGetOption("_kde-filters", count, options);
	const char *color = cupsGetOption("Color", count, options);
	const char *staple = cupsGetOption("Staple", count, options);
	const bool filtersMatch = expectedFilters
		? (filters && strcmp(filters, expectedFilters) == 0)
		: (filters == nullptr);
	const bool colorMatch = expectedColor
		? (color && strcmp(color, expectedColor) == 0)
		: (color == nullptr);
	const bool stapleMatch = expectedStaple
		? (staple && strcmp(staple, expectedStaple) == 0)
		: (staple == nullptr);
	cupsFreeOptions(count, options);
	return filtersMatch && colorMatch && stapleMatch;
}

static bool checkNoOptions(const char *line)
{
	const char *destination = strchr(line, ' ');
	const char *options = destination ? strchr(destination + 1, ' ') : nullptr;
	int count = 0;
	cups_option_t *parsed = nullptr;
	count = cupsParseOptions(options ? options + 1 : "", 0, &parsed);
	const bool empty = count == 0 && cupsGetOption("_kde-filters", count, parsed) == nullptr;
	cupsFreeOptions(count, parsed);
	return empty;
}

static bool checkFile(const char *path)
{
	TQFile file(path);
	if (!file.open(IO_ReadOnly))
	{
		reportFailure("could not read serialized options", TQString::fromLocal8Bit(path));
		return false;
	}
	TQTextStream stream(&file);
	bool sawDefault = false;
	bool sawEmptyOnly = false;
	bool sawChain = false;
	bool sawInstance = false;
	bool sawLiteralTrue = false;
	while (!stream.atEnd())
	{
		const TQString line = stream.readLine();
		if (line.startsWith("Dest TDEVirtual "))
			sawDefault = checkOptions(line.local8Bit(), nullptr, "true", nullptr);
		else if (line == "Dest TDEEmpty")
			sawEmptyOnly = checkNoOptions(line.local8Bit());
		else if (line.startsWith("Dest TDEChain "))
			sawChain = checkOptions(line.local8Bit(), "psselect,psnup", "false", "true");
		else if (line.startsWith("Dest TDEVirtual/copy "))
			sawInstance = checkOptions(line.local8Bit(), "psselect", "true", nullptr);
		else if (line.startsWith("Dest TDELiteralTrue "))
			sawLiteralTrue = checkOptions(line.local8Bit(), "true", nullptr, nullptr);
	}
	file.close();
	if (!sawDefault) { reportFailure("CUPS boolean option or absent filter option changed"); return false; }
	if (!sawEmptyOnly) { reportFailure("empty-only filter list was not serialized as an option-free CUPS destination"); return false; }
	if (!sawChain) { reportFailure("filter chain or boolean options changed"); return false; }
	if (!sawInstance) { reportFailure("printer-instance options changed"); return false; }
	if (!sawLiteralTrue) { reportFailure("non-empty literal true filter ID was not preserved"); return false; }
	return true;
}

int main(int argc, char **argv)
{
	TestEnvironment environment;
	if (!environment.valid())
	{
		reportFailure("could not create isolated HOME/TDEHOME/TMPDIR", environment.path());
		return 1;
	}

	(void)argc;
	(void)argv;
	TDEInstance instance("kmvirtualmanagertest");

	char path[PATH_MAX];
	snprintf(path, sizeof(path), "%s/options-XXXXXX", environment.path());
	const int fd = mkstemp(path);
	if (fd < 0)
	{
		reportFailure("could not create options fixture");
		return 1;
	}
	close(fd);

	TestKMManager manager;
	TestKMVirtualManager virtualManager(&manager);
	KMPrinter *printer = new KMPrinter;
	printer->setName("TDEVirtual");
	TQMap<TQString, TQString> options;
	options.insert("_kde-filters", TQString::fromLatin1(""));
	options.insert("Color", TQString::fromLatin1("true"));
	printer->setDefaultOptions(options);
	manager.addTestPrinter(printer);

	printer = new KMPrinter;
	printer->setName("TDEEmpty");
	options.clear();
	options.insert("_kde-filters", TQString::fromLatin1(""));
	printer->setDefaultOptions(options);
	manager.addTestPrinter(printer);

	printer = new KMPrinter;
	printer->setName("TDELiteralTrue");
	options.clear();
	options.insert("_kde-filters", "true");
	printer->setDefaultOptions(options);
	manager.addTestPrinter(printer);

	printer = new KMPrinter;
	printer->setName("TDEChain");
	options.clear();
	options.insert("_kde-filters", "psselect,psnup");
	options.insert("Color", "false");
	options.insert("Staple", "true");
	printer->setDefaultOptions(options);
	manager.addTestPrinter(printer);

	printer = new KMPrinter;
	printer->setName("TDEVirtual/copy");
	options.clear();
	options.insert("_kde-filters", "psselect");
	options.insert("Color", "true");
	printer->setDefaultOptions(options);
	manager.addTestPrinter(printer);

	const TQString savedPath = TQString::fromLocal8Bit(path);
	virtualManager.save(savedPath);
	if (!checkFile(path))
		return 1;

	TestKMManager rereadManager;
	TestKMVirtualManager rereadVirtualManager(&rereadManager);
	rereadManager.addRealPrinter("TDEVirtual");
	rereadManager.addRealPrinter("TDEEmpty");
	rereadManager.addRealPrinter("TDEChain");
	rereadManager.addRealPrinter("TDELiteralTrue");
	rereadVirtualManager.load(savedPath);
	if (!rereadManager.findPrinter("TDEVirtual")
		|| !rereadManager.findPrinter("TDEEmpty")
		|| !rereadManager.findPrinter("TDEChain")
		|| !rereadManager.findPrinter("TDEVirtual/copy")
		|| !rereadManager.findPrinter("TDELiteralTrue"))
	{
		reportFailure("serialized destinations did not load", savedPath);
		return 1;
	}
	if (!rereadManager.findPrinter("TDEEmpty")->defaultOption("_kde-filters").isNull())
	{
		reportFailure("empty-only filter option became non-empty after load");
		return 1;
	}
	const TQString cyclePath = savedPath + ".cycle";
	rereadVirtualManager.save(cyclePath);
	if (!checkFile(cyclePath.local8Bit()))
		return 1;

	const TQString globalPath = savedPath + ".global";
	const TQString localPath = savedPath + ".local";
	if (!writeFile(globalPath, "Dest TDEVirtual _kde-filters=psselect Color=true\n")
		|| !writeFile(localPath, "Dest TDEVirtual Color=false\n"))
		return 1;
	TestKMManager mergedManager;
	TestKMVirtualManager mergedVirtualManager(&mergedManager);
	mergedManager.addRealPrinter("TDEVirtual");
	mergedManager.addRealPrinter("TDEEmpty");
	mergedVirtualManager.load(globalPath);
	if (!mergedManager.findPrinter("TDEVirtual")
		|| mergedManager.findPrinter("TDEVirtual")->defaultOption("_kde-filters") != "psselect")
	{
		reportFailure("global filter fixture was not loaded");
		return 1;
	}
	mergedVirtualManager.load(localPath);
	if (!mergedManager.findPrinter("TDEVirtual")
		|| !mergedManager.findPrinter("TDEVirtual")->defaultOption("_kde-filters").isNull()
		|| mergedManager.findPrinter("TDEVirtual")->defaultOption("Color") != "false")
	{
		reportFailure("local destination inherited a filter from the global definition");
		return 1;
	}

	const TQString emptyGlobalPath = savedPath + ".empty-global";
	if (!writeFile(emptyGlobalPath, "Dest TDEEmpty _kde-filters=psselect\n"))
		return 1;
	mergedVirtualManager.load(emptyGlobalPath);
	if (!mergedManager.findPrinter("TDEEmpty")
		|| mergedManager.findPrinter("TDEEmpty")->defaultOption("_kde-filters") != "psselect")
	{
		reportFailure("global filter fixture for empty-only destination was not loaded");
		return 1;
	}
	mergedVirtualManager.load(savedPath);
	if (!mergedManager.findPrinter("TDEEmpty")
		|| !mergedManager.findPrinter("TDEEmpty")->defaultOption("_kde-filters").isNull())
	{
		reportFailure("empty-only local destination inherited the global filter");
		return 1;
	}

	return 0;
}
