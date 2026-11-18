/* This file is part of the KDE libraries
   Copyright (C) 1999,2000 Kurt Granroth <granroth@kde.org>

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License version 2 as published by the Free Software Foundation.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; see the file COPYING.LIB.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.
*/

#ifndef _KSTDACTION_PRIVATE_H_
#define _KSTDACTION_PRIVATE_H_

#include <tdelocale.h>
#include <tdestdaccel.h>

namespace KStdAction
{

struct KStdActionInfo
{
	StdAction id;
	TDEStdAccel::StdAccel idAccel;
	const char* psName;
	const char* psLabel;
	const char* psWhatsThis;
	const char* psIconName;
};

static const KStdActionInfo g_rgActionInfo[] =
{
	{ New,           TDEStdAccel::New, "file_new", I18N_NOOP("&New"), nullptr, "document-new" },
	{ Open,          TDEStdAccel::Open, "file_open", I18N_NOOP("&Open..."), nullptr, "document-open" },
	{ OpenRecent,    TDEStdAccel::AccelNone, "file_open_recent", I18N_NOOP("Open &Recent"), nullptr, "document-open" },
	{ Save,          TDEStdAccel::Save, "file_save", I18N_NOOP("&Save"), nullptr, "document-save" },
	{ SaveAs,        TDEStdAccel::AccelNone, "file_save_as", I18N_NOOP("Save &As..."), nullptr, "document-save-as" },
	{ Revert,        TDEStdAccel::AccelNone, "file_revert", I18N_NOOP("Re&vert"), nullptr, "revert" },
	{ Close,         TDEStdAccel::Close, "file_close", I18N_NOOP("&Close"), nullptr, "window-close" },
	{ Print,         TDEStdAccel::Print, "file_print", I18N_NOOP("&Print..."), nullptr, "document-print" },
	{ PrintPreview,  TDEStdAccel::AccelNone, "file_print_preview", I18N_NOOP("Print Previe&w..."), nullptr, "document-print-preview" },
	{ Mail,          TDEStdAccel::AccelNone, "file_mail", I18N_NOOP("&Mail..."), nullptr, "mail-send" },
	{ Quit,          TDEStdAccel::Quit, "file_quit", I18N_NOOP("&Quit"), nullptr, "application-exit" },

	{ Undo,          TDEStdAccel::Undo, "edit_undo", I18N_NOOP("&Undo"), nullptr, "edit-undo" },
	{ Redo,          TDEStdAccel::Redo, "edit_redo", I18N_NOOP("Re&do"), nullptr, "edit-redo" },
	{ Cut,           TDEStdAccel::Cut, "edit_cut", I18N_NOOP("Cu&t"), nullptr, "edit-cut" },
	{ Copy,          TDEStdAccel::Copy, "edit_copy", I18N_NOOP("&Copy"), nullptr, "edit-copy" },
	{ Paste,         TDEStdAccel::Paste, "edit_paste", I18N_NOOP("&Paste"), nullptr, "edit-paste" },
	{ PasteText,     TDEStdAccel::Paste, "edit_paste", I18N_NOOP("&Paste"), nullptr, "edit-paste" },
	{ Clear,         TDEStdAccel::AccelNone, "edit_clear", I18N_NOOP("C&lear"), nullptr, "edit-clear" },
	{ SelectAll,     TDEStdAccel::SelectAll, "edit_select_all", I18N_NOOP("Select &All"), nullptr, nullptr },
	{ Deselect,      TDEStdAccel::Deselect, "edit_deselect", I18N_NOOP("Dese&lect"), nullptr, nullptr },
	{ Find,          TDEStdAccel::Find, "edit_find", I18N_NOOP("&Find..."), nullptr, "edit-find" },
	{ FindNext,      TDEStdAccel::FindNext, "edit_find_next", I18N_NOOP("Find &Next"), nullptr, "go-next" },
	// FIXME: rename edit_find_last to edit_find_prev for KDE 4
	{ FindPrev,      TDEStdAccel::FindPrev, "edit_find_last", I18N_NOOP("Find Pre&vious"), nullptr, "go-previous" },
	{ Replace,       TDEStdAccel::Replace, "edit_replace", I18N_NOOP("&Replace..."), nullptr, nullptr },

	{ ActualSize,    TDEStdAccel::AccelNone, "view_actual_size", I18N_NOOP("&Actual Size"), nullptr, "zoom-original" },
	{ FitToPage,     TDEStdAccel::AccelNone, "view_fit_to_page", I18N_NOOP("&Fit to Page"), nullptr, "view_fit_window" },
	{ FitToWidth,    TDEStdAccel::AccelNone, "view_fit_to_width", I18N_NOOP("Fit to Page &Width"), nullptr, "view_fit_width" },
	{ FitToHeight,   TDEStdAccel::AccelNone, "view_fit_to_height", I18N_NOOP("Fit to Page &Height"), nullptr, "view_fit_height" },
	{ ZoomIn,        TDEStdAccel::ZoomIn, "view_zoom_in", I18N_NOOP("Zoom &In"), nullptr, "zoom-in" },
	{ ZoomOut,       TDEStdAccel::ZoomOut, "view_zoom_out", I18N_NOOP("Zoom &Out"), nullptr, "zoom-out" },
	{ Zoom,          TDEStdAccel::AccelNone, "view_zoom", I18N_NOOP("&Zoom..."), nullptr, "viewmag" },
        // KDE4: give Redisplay the shortcut TDEStdAccel::AccelReload
	{ Redisplay,     TDEStdAccel::AccelNone, "view_redisplay", I18N_NOOP("&Redisplay"), nullptr, "reload" },

	{ Up,            TDEStdAccel::Up, "go_up", I18N_NOOP("&Up"), nullptr, "go-up" },
	// The following three have special i18n() needs for sLabel
	{ Back,          TDEStdAccel::Back, "go_back", nullptr, nullptr, "back" },
	{ Forward,       TDEStdAccel::Forward, "go_forward", nullptr, nullptr, "forward" },
	{ Home,          TDEStdAccel::Home, "go_home", nullptr, nullptr, "go-home" },
	{ Prior,         TDEStdAccel::Prior, "go_previous", I18N_NOOP("&Previous Page"), nullptr, "back" },
	{ Next,          TDEStdAccel::Next, "go_next", I18N_NOOP("&Next Page"), nullptr, "forward" },
	{ Goto,          TDEStdAccel::AccelNone, "go_goto", I18N_NOOP("&Go To..."), nullptr, nullptr },
	{ GotoPage,      TDEStdAccel::AccelNone, "go_goto_page", I18N_NOOP("&Go to Page..."), nullptr, "goto" },
	{ GotoLine,      TDEStdAccel::GotoLine, "go_goto_line", I18N_NOOP("&Go to Line..."), nullptr, nullptr },
	{ FirstPage,     TDEStdAccel::Home, "go_first", I18N_NOOP("&First Page"), nullptr, "go-first" },
	{ LastPage,      TDEStdAccel::End, "go_last", I18N_NOOP("&Last Page"), nullptr, "go-last" },

	{ AddBookmark,   TDEStdAccel::AddBookmark, "bookmark_add", I18N_NOOP("&Add Bookmark"), nullptr, "bookmark_add" },
	{ EditBookmarks, TDEStdAccel::AccelNone, "bookmark_edit", I18N_NOOP("&Edit Bookmarks"), nullptr, "bookmark" },

	{ Spelling,      TDEStdAccel::AccelNone, "tools_spelling", I18N_NOOP("&Spelling..."), nullptr, "tools-check-spelling" },

	{ ShowMenubar,   TDEStdAccel::ShowMenubar, "options_show_menubar", I18N_NOOP("Show &Menubar"), nullptr, "showmenu" },
	{ ShowToolbar,   TDEStdAccel::AccelNone, "options_show_toolbar", I18N_NOOP("Show &Toolbar"), nullptr, nullptr },
	{ ShowStatusbar, TDEStdAccel::AccelNone, "options_show_statusbar", I18N_NOOP("Show St&atusbar"), nullptr, nullptr },
	{ FullScreen,    TDEStdAccel::FullScreen, "fullscreen", I18N_NOOP("F&ull Screen Mode"), nullptr, "view-fullscreen" },
	{ SaveOptions,   TDEStdAccel::AccelNone, "options_save_options", I18N_NOOP("&Save Settings"), nullptr, nullptr },
	{ KeyBindings,   TDEStdAccel::AccelNone, "options_configure_keybinding", I18N_NOOP("Configure S&hortcuts..."), nullptr,"configure_shortcuts" },
	{ Preferences,   TDEStdAccel::AccelNone, "options_configure", I18N_NOOP("&Configure %1..."), nullptr, "configure" },
	{ ConfigureToolbars, TDEStdAccel::AccelNone, "options_configure_toolbars", I18N_NOOP("Configure Tool&bars..."), nullptr,"configure_toolbars" },
	{ ConfigureNotifications, TDEStdAccel::AccelNone, "options_configure_notifications", I18N_NOOP("Configure &Notifications..."), nullptr, "knotify" },

	// the idea here is that Contents is used in menus, and Help in dialogs, so both share the same
	// shortcut
	{ Help,          TDEStdAccel::Help, "help", nullptr, nullptr, "help" },
	{ HelpContents,  TDEStdAccel::Help, "help_contents", I18N_NOOP("%1 &Handbook"), nullptr, "contents" },
	{ WhatsThis,     TDEStdAccel::WhatsThis, "help_whats_this", I18N_NOOP("What's &This?"), nullptr, "contexthelp" },
	{ TipofDay,      TDEStdAccel::AccelNone, "help_show_tip", I18N_NOOP("Tip of the &Day"), nullptr, "idea" },
	{ ReportBug,     TDEStdAccel::AccelNone, "help_report_bug", I18N_NOOP("&Report Bug/Request Enhancement..."), nullptr, "bug" },
	{ SwitchApplicationLanguage,     TDEStdAccel::AccelNone, "switch_application_language", I18N_NOOP("Switch application &language..."), nullptr, "preferences-desktop-locale" },
	{ AboutApp,      TDEStdAccel::AccelNone, "help_about_app", I18N_NOOP("&About %1"), nullptr, nullptr },
	{ AboutKDE,      TDEStdAccel::AccelNone, "help_about_kde", I18N_NOOP("About &TDE"), nullptr,"about_kde" },
	{ ActionNone, TDEStdAccel::AccelNone, nullptr, nullptr, nullptr, nullptr }
};

inline const KStdActionInfo* infoPtr( StdAction id )
{
	for( uint i = 0; g_rgActionInfo[i].id != ActionNone; i++ ) {
		if( g_rgActionInfo[i].id == id )
			return &g_rgActionInfo[i];
	}
	return nullptr;
}

static inline TQStringList internal_stdNames()
{
    TQStringList result;

    for( uint i = 0; g_rgActionInfo[i].id != ActionNone; i++ )
        if (g_rgActionInfo[i].psLabel)
            result.append(i18n(g_rgActionInfo[i].psLabel));
    return result;
}

}

#endif
