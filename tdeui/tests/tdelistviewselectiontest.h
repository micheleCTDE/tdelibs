/*
 * Copyright (C) 2026 Trinity Desktop Project
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef TDELISTVIEWSELECTIONTEST_H
#define TDELISTVIEWSELECTIONTEST_H

#include <tqobject.h>

class SelectionObserver : public TQObject
{
    TQ_OBJECT
public:
    SelectionObserver() : changes( 0 ) {}
    int changes;

public slots:
    void selectionChanged() { ++changes; }
};

class TDEListView;
class TQListViewItem;

class SelectionReparentObserver : public TQObject
{
    TQ_OBJECT
public:
    enum Action { MoveWithinView, TransferView, MakeUnselectable,
                   DetachItem, DestroyItem, ReenterSelectAll,
                   SelectCollapsedItem };
    SelectionReparentObserver( TDEListView *view, TQListViewItem *item )
        : m_view( view ), m_destination( 0 ), m_item( item ),
          m_action( MoveWithinView ), m_armed( false ), m_moved( false ),
          m_destroyed( false ) {}
    SelectionReparentObserver( TDEListView *view, TDEListView *destination,
                               TQListViewItem *item, Action action )
        : m_view( view ), m_destination( destination ), m_item( item ),
          m_action( action ), m_armed( false ), m_moved( false ),
          m_destroyed( false ) {}
    void arm() { m_armed = true; }
    bool moved() const { return m_moved; }
    bool destroyed() const { return m_destroyed; }

public slots:
    void reparentSelectedItem();

private:
    TDEListView *m_view;
    TDEListView *m_destination;
    TQListViewItem *m_item;
    Action m_action;
    bool m_armed;
    bool m_moved;
    bool m_destroyed;
};

#endif
