/*
 * Copyright (C) 2026 Trinity Desktop Project
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <tdeapplication.h>
#include <tdeaboutdata.h>
#include <tdecmdlineargs.h>
#include <tdelistview.h>
#include <tqkeycode.h>
#include <tqevent.h>
#include <tqdatetime.h>
#include "tdelistviewselectiontest.h"

#include <iostream>

static int failures = 0;
static TDEApplication *appInstance = 0;

static void check( bool condition, const char *message )
{
    if ( !condition ) {
        std::cerr << "FAIL: " << message << std::endl;
        ++failures;
    }
}

void SelectionReparentObserver::reparentSelectedItem()
{
    if ( m_armed && !m_moved ) {
        m_moved = true;
        switch ( m_action ) {
        case MoveWithinView:
            m_view->moveItem( m_item, nullptr, nullptr );
            break;
        case TransferView:
            m_item->parent()->takeItem( m_item );
            m_destination->insertItem( m_item );
            break;
        case MakeUnselectable:
            m_item->setSelectable( false );
            break;
        case DetachItem:
            m_item->parent()->takeItem( m_item );
            break;
        case DestroyItem:
            m_item->parent()->takeItem( m_item );
            delete m_item;
            m_destroyed = true;
            break;
        case ReenterSelectAll:
            m_view->selectAll( true );
            break;
        case SelectCollapsedItem:
            m_item->setSelected( true );
            break;
        }
    }
}

static TDEListViewItem *addTree( TDEListView &view,
                                TDEListViewItem *&branch,
                                TDEListViewItem *&inner,
                                TDEListViewItem *&leaf,
                                TDEListViewItem *&sibling )
{
    TDEListViewItem *root = new TDEListViewItem( &view, "root" );
    branch = new TDEListViewItem( root, "branch" );
    inner = new TDEListViewItem( branch, "inner" );
    leaf = new TDEListViewItem( inner, "leaf" );
    sibling = new TDEListViewItem( root, "sibling" );
    root->setOpen( true );
    branch->setOpen( false );
    inner->setOpen( false );
    return root;
}

static void testSelectAll( TDEListView::SelectionModeExt mode )
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( mode );
    TDEListViewItem *branch = 0;
    TDEListViewItem *inner = 0;
    TDEListViewItem *leaf = 0;
    TDEListViewItem *sibling = 0;
    TDEListViewItem *root = addTree( view, branch, inner, leaf, sibling );
    view.selectAll( true );
    check( root->isSelected(), "select-all selects visible root" );
    check( branch->isSelected(), "select-all selects visible collapsed branch" );
    check( sibling->isSelected(), "select-all selects visible sibling" );
    check( !inner->isSelected(), "select-all skips nested collapsed branch" );
    check( !leaf->isSelected(), "select-all does not select collapsed descendant" );

    branch->setOpen( true );
    view.selectAll( true );
    check( inner->isSelected(), "select-all selects inner row after parent expansion" );
    check( !leaf->isSelected(), "select-all skips leaf below collapsed inner row" );
    inner->setOpen( true );
    view.selectAll( true );
    check( leaf->isSelected(), "select-all selects leaf after every ancestor expands" );

    leaf->setSelected( true );
    branch->setOpen( false );
    view.selectAll( true );
    check( leaf->isSelected(), "select-all preserves selection made before collapse" );
    TQPtrList<TQListViewItem> selected = view.selectedItems( true );
    check( selected.find( leaf ), "selected-items retains preselected collapsed descendant" );
    view.selectAll( false );
    check( !root->isSelected() && !branch->isSelected() &&
           !leaf->isSelected() && !sibling->isSelected(),
           "deselect-all clears visible and collapsed items" );
}

static void testFilteredItemsAndSignals()
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *filtered = new TDEListViewItem( &view, "filtered" );
    TDEListViewItem *visible = new TDEListViewItem( &view, "visible" );
    filtered->setVisible( false );
    filtered->setSelected( true );

    SelectionObserver observer;
    TQObject::connect( &view, TQ_SIGNAL(selectionChanged()),
                       &observer, TQ_SLOT(selectionChanged()) );
    view.selectAll( true );
    check( !filtered->isSelected(), "select-all clears filtered items" );
    check( visible->isSelected(), "select-all selects unfiltered items" );
    check( observer.changes == 1, "select-all emits one change signal" );
    view.selectAll( true );
    check( observer.changes == 2, "select-all preserves its historical signal on a no-op" );
    view.selectAll( false );
    check( observer.changes == 3, "deselect-all emits one change signal" );
    view.selectAll( false );
    check( observer.changes == 3, "no-op deselect-all emits no change signal" );
}

static void testFlatListAndModes()
{
    TDEListView flat;
    flat.addColumn( "item" );
    flat.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *one = new TDEListViewItem( &flat, "one" );
    TDEListViewItem *two = new TDEListViewItem( &flat, "two" );
    flat.selectAll( true );
    check( one->isSelected() && two->isSelected(),
           "flat list retains select-all behavior" );

    TDEListView single;
    single.addColumn( "item" );
    single.setSelectionModeExt( TDEListView::Single );
    TDEListViewItem *current = new TDEListViewItem( &single, "current" );
    single.setCurrentItem( current );
    single.selectAll( true );
    check( current->isSelected(), "single mode keeps current-item behavior" );
    single.selectAll( false );
    check( !current->isSelected(), "single mode can deselect current item" );

    TDEListView none;
    none.addColumn( "item" );
    none.setSelectionModeExt( TDEListView::NoSelection );
    TDEListViewItem *notSelectable = new TDEListViewItem( &none, "item" );
    none.setCurrentItem( notSelectable );
    none.selectAll( true );
    check( !notSelectable->isSelected(), "no-selection mode remains unselectable" );
}

static void testCtrlA()
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *branch = 0;
    TDEListViewItem *inner = 0;
    TDEListViewItem *leaf = 0;
    TDEListViewItem *sibling = 0;
    TDEListViewItem *root = addTree( view, branch, inner, leaf, sibling );
    view.show();
    TQApplication::sendPostedEvents();
    appInstance->processEvents();

    TQKeyEvent key( TQEvent::KeyPress, TQt::Key_A, 'a', TQt::ControlButton );
    TQApplication::sendEvent( &view, &key );
    check( root->isSelected() && branch->isSelected() && sibling->isSelected(),
           "Ctrl+A selects displayed rows" );
    check( !leaf->isSelected(), "Ctrl+A skips descendant under collapsed branch" );
}

class MouseTestListView : public TDEListView
{
public:
    void sendContentsMousePress( TQMouseEvent *event )
    {
        contentsMousePressEvent( event );
    }

    void sendContentsMouseRelease( TQMouseEvent *event )
    {
        contentsMouseReleaseEvent( event );
    }
};

static void clickItem( MouseTestListView &view, TQListViewItem *item, int state )
{
    TQRect rect = view.itemRect( item );
    TQPoint pos = view.viewportToContents( TQPoint( 10, rect.center().y() ) );
    TQMouseEvent press( TQEvent::MouseButtonPress, pos, TQt::LeftButton, state );
    view.sendContentsMousePress( &press );
    TQMouseEvent release( TQEvent::MouseButtonRelease, pos, TQt::LeftButton, state );
    view.sendContentsMouseRelease( &release );
    appInstance->processEvents();
}

static void testMouseShiftRange( TDEListView::SelectionModeExt mode )
{
    MouseTestListView view;
    view.addColumn( "item" );
    view.setSorting( -1 );
    view.setSelectionModeExt( mode );
    TDEListViewItem *first = new TDEListViewItem( &view, "first" );
    TDEListViewItem *second = new TDEListViewItem( &view, "second" );
    TDEListViewItem *third = new TDEListViewItem( &view, "third" );
    TDEListViewItem *folder = new TDEListViewItem( &view, "folder" );
    TDEListViewItem *hidden = new TDEListViewItem( folder, "hidden" );
    TDEListViewItem *last = new TDEListViewItem( &view, "last" );
    view.resize( 300, 240 );
    view.show();
    appInstance->processEvents();

    clickItem( view, first, 0 );
    clickItem( view, last, TQt::ShiftButton );
    check( first->isSelected() && second->isSelected() && third->isSelected()
           && folder->isSelected() && last->isSelected(),
           "shift-click selects every visible row across independent roots" );
    check( !hidden->isSelected(), "shift-click interval skips collapsed descendants" );

    if ( mode == TDEListView::FileManager ) {
        clickItem( view, second, TQt::ControlButton );
        check( !second->isSelected(), "FileManager control-click toggles a selected row off" );
        clickItem( view, second, TQt::ControlButton );
        check( second->isSelected(), "FileManager control-click reselects the toggled row" );
        check( first->isSelected() && folder->isSelected() && last->isSelected(),
               "FileManager control-click preserves other selected rows" );
    }
}

static void testMouseMultiToggle()
{
    MouseTestListView view;
    view.addColumn( "item" );
    view.setSorting( -1 );
    view.setSelectionModeExt( TDEListView::Multi );
    TDEListViewItem *one = new TDEListViewItem( &view, "one" );
    TDEListViewItem *folder = new TDEListViewItem( &view, "folder" );
    TDEListViewItem *hidden = new TDEListViewItem( folder, "hidden" );
    TDEListViewItem *two = new TDEListViewItem( &view, "two" );
    folder->setOpen( false );
    view.resize( 300, 240 );
    view.show();
    appInstance->processEvents();

    clickItem( view, one, 0 );
    clickItem( view, two, TQt::ControlButton );
    check( one->isSelected() && two->isSelected(),
           "multi mode control-click adds another visible item" );
    clickItem( view, two, TQt::ControlButton );
    check( one->isSelected() && !two->isSelected(),
           "multi mode control-click toggles without changing other selection" );
    check( !hidden->isSelected(), "multi mode mouse selection skips collapsed children" );
}

static void testMouseMultiShiftDoesNotSelectRange()
{
    MouseTestListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Multi );
    TDEListViewItem *first = new TDEListViewItem( &view, "first" );
    TDEListViewItem *second = new TDEListViewItem( &view, "second" );
    TDEListViewItem *folder = new TDEListViewItem( &view, "folder" );
    TDEListViewItem *hidden = new TDEListViewItem( folder, "hidden" );
    TDEListViewItem *last = new TDEListViewItem( &view, "last" );
    folder->setOpen( false );
    view.resize( 300, 240 );
    view.show();
    appInstance->processEvents();

    clickItem( view, first, 0 );
    clickItem( view, last, TQt::ShiftButton );
    check( first->isSelected() && last->isSelected(),
           "Multi mode retains independent selections on Shift-click" );
    check( !second->isSelected() && !folder->isSelected(),
           "Multi mode does not interpret Shift-click as a range" );
    check( !hidden->isSelected(),
           "Multi mode does not select descendants under a collapsed branch" );
}

static void testHiddenSelectionContract()
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *root = new TDEListViewItem( &view, "root" );
    TDEListViewItem *branch = new TDEListViewItem( root, "branch" );
    TDEListViewItem *nested = new TDEListViewItem( branch, "nested" );
    TDEListViewItem *leaf = new TDEListViewItem( nested, "leaf" );
    TDEListViewItem *otherRoot = new TDEListViewItem( &view, "other-root" );
    TDEListViewItem *otherLeaf = new TDEListViewItem( otherRoot, "other-leaf" );
    root->setOpen( true );
    branch->setOpen( true );
    nested->setOpen( true );
    otherRoot->setOpen( true );
    leaf->setSelected( true );
    otherLeaf->setSelected( true );

    branch->setOpen( false );
    otherRoot->setOpen( false );
    TQPtrList<TQListViewItem> selected = view.selectedItems( true );
    check( leaf->isSelected() && otherLeaf->isSelected(),
           "collapsing ancestors preserves explicit selection state" );
    bool hasLeaf = false;
    bool hasOtherLeaf = false;
    for ( TQListViewItem *item = selected.first(); item; item = selected.next() ) {
        hasLeaf = hasLeaf || item == leaf;
        hasOtherLeaf = hasOtherLeaf || item == otherLeaf;
    }
    check( hasLeaf && hasOtherLeaf,
           "selected-items includes previously selected hidden descendants" );
    TQPtrList<TQListViewItem> visibleSelection = view.selectedItems( false );
    check( leaf->isVisible() && visibleSelection.find( leaf ),
           "legacy visible-only selection API uses item visibility, not ancestor state" );

    view.selectAll( true );
    check( leaf->isSelected() && otherLeaf->isSelected(),
           "select-all does not discard explicit hidden selections" );
    view.selectAll( false );
    check( !leaf->isSelected() && !otherLeaf->isSelected(),
           "deselect-all clears selections hidden in every root" );
}

static void testCurrentItemHiddenNavigation()
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::FileManager );
    TDEListViewItem *root = new TDEListViewItem( &view, "root" );
    TDEListViewItem *branch = new TDEListViewItem( root, "branch" );
    TDEListViewItem *leaf = new TDEListViewItem( branch, "leaf" );
    TDEListViewItem *nextRoot = new TDEListViewItem( &view, "z-next-root" );
    root->setOpen( true );
    branch->setOpen( false );
    view.setCurrentItem( leaf );
    view.show();
    appInstance->processEvents();
    view.setFocus();
    check( view.currentItem() == leaf && !branch->isOpen(),
           "navigation fixture keeps the current item below a collapsed ancestor" );

    TQKeyEvent down( TQEvent::KeyPress, TQt::Key_Down, 0, TQt::NoButton );
    TQApplication::sendEvent( &view, &down );
    check( view.currentItem() == nextRoot,
           "file-manager navigation from a hidden current item reaches next visible row" );
}

static void testReparentDuringSelectionSignal()
{
    MouseTestListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *first = new TDEListViewItem( &view, "first" );
    TDEListViewItem *branch = new TDEListViewItem( &view, "branch" );
    TDEListViewItem *moving = new TDEListViewItem( branch, "moving" );
    TDEListViewItem *last = new TDEListViewItem( &view, "last" );
    branch->setOpen( false );
    view.resize( 300, 240 );
    view.show();
    appInstance->processEvents();
    clickItem( view, first, 0 );

    SelectionReparentObserver observer( &view, moving );
    TQObject::connect( &view, TQ_SIGNAL(selectionChanged()),
                       &observer, TQ_SLOT(reparentSelectedItem()) );
    observer.arm();
    clickItem( view, last, TQt::ShiftButton );
    check( observer.moved(), "selection callback reparented a collapsed item" );
    check( moving->parent() == nullptr && moving->isSelectable(),
           "callback reparenting leaves selectability unchanged" );
}

static void testCallbacksDoNotLeakGuardState( SelectionReparentObserver::Action action )
{
    MouseTestListView view;
    TDEListView destination;
    view.addColumn( "item" );
    destination.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *first = new TDEListViewItem( &view, "first" );
    TDEListViewItem *branch = new TDEListViewItem( &view, "branch" );
    TDEListViewItem *moving = new TDEListViewItem( branch, "moving" );
    TDEListViewItem *last = new TDEListViewItem( &view, "last" );
    branch->setOpen( false );
    view.resize( 300, 240 );
    view.show();
    appInstance->processEvents();
    clickItem( view, first, 0 );

    SelectionReparentObserver observer( &view, &destination, moving, action );
    TQObject::connect( &view, TQ_SIGNAL(selectionChanged()),
                       &observer, TQ_SLOT(reparentSelectedItem()) );
    observer.arm();
    clickItem( view, last, TQt::ShiftButton );
    check( observer.moved(), "synchronous callback ran during range selection" );

    if ( action == SelectionReparentObserver::TransferView ) {
        check( moving->listView() == &destination && moving->isSelectable(),
               "transferred item retains its selectable state" );
        check( !moving->isSelected(), "transferred collapsed item was not selected" );
    }
    else if ( action == SelectionReparentObserver::MoveWithinView ) {
        check( moving->parent() == nullptr && moving->isSelectable(),
               "same-view reparent preserves item selectability" );
    }
    else if ( action == SelectionReparentObserver::MakeUnselectable ) {
        check( !moving->isSelectable(), "callback selectability change is preserved" );
    }
    else if ( action == SelectionReparentObserver::DetachItem ) {
        check( !moving->listView() && moving->isSelectable(),
               "detached item retains selectable state" );
        delete moving;
    }
    else if ( action == SelectionReparentObserver::DestroyItem ) {
        check( observer.destroyed(), "callback can destroy a protected item safely" );
    }
    else if ( action == SelectionReparentObserver::ReenterSelectAll ) {
        check( !moving->isSelected(), "reentrant select-all still skips collapsed item" );
        check( first->isSelected() && branch->isSelected() && last->isSelected(),
               "reentrant select-all selects the displayed rows" );
    }
    else if ( action == SelectionReparentObserver::SelectCollapsedItem ) {
        check( !moving->isSelected(),
               "selection callback cannot add a collapsed item during range selection" );
    }
}

static void benchmarkUnmodifiedMouseClicks( const char *description,
                                            MouseTestListView &view,
                                            TQListViewItem *target )
{
    TQRect rect = view.itemRect( target );
    TQPoint pos = view.viewportToContents( TQPoint( 10, rect.center().y() ) );
    TQTime timer;
    timer.start();
    for ( int i = 0; i < 200; ++i ) {
        TQMouseEvent press( TQEvent::MouseButtonPress, pos, TQt::LeftButton, 0 );
        view.sendContentsMousePress( &press );
        TQMouseEvent release( TQEvent::MouseButtonRelease, pos, TQt::LeftButton, 0 );
        view.sendContentsMouseRelease( &release );
    }
    std::cout << description << " 200 plain clicks: " << timer.elapsed() << " ms"
              << std::endl;
}

static void testLargeListPlainClickFastPath()
{
    MouseTestListView flat;
    flat.addColumn( "item" );
    flat.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *flatTarget = nullptr;
    for ( int i = 0; i < 10000; ++i ) {
        TDEListViewItem *item = new TDEListViewItem( &flat, TQString::number( i ) );
        if ( i == 0 ) flatTarget = item;
    }
    flat.resize( 300, 240 );
    flat.show();
    appInstance->processEvents();
    benchmarkUnmodifiedMouseClicks( "flat-10000", flat, flatTarget );

    MouseTestListView tree;
    tree.addColumn( "item" );
    tree.setSelectionModeExt( TDEListView::Extended );
    TDEListViewItem *root = new TDEListViewItem( &tree, "root" );
    TDEListViewItem *child = nullptr;
    for ( int i = 0; i < 10000; ++i ) {
        TDEListViewItem *item = new TDEListViewItem( root, TQString::number( i ) );
        if ( i == 0 ) child = item;
    }
    root->setOpen( false );
    tree.resize( 300, 240 );
    tree.show();
    appInstance->processEvents();
    benchmarkUnmodifiedMouseClicks( "tree-10001", tree, root );
    check( child != nullptr, "large collapsed tree fixture was created" );
}

static void testFileManagerKeyboardRange()
{
    TDEListView view;
    view.addColumn( "item" );
    view.setSelectionModeExt( TDEListView::FileManager );
    TDEListViewItem *first = new TDEListViewItem( &view, "first" );
    TDEListViewItem *folder = new TDEListViewItem( &view, "folder" );
    TDEListViewItem *hidden = new TDEListViewItem( folder, "hidden" );
    TDEListViewItem *last = new TDEListViewItem( &view, "last" );
    folder->setOpen( false );
    view.setCurrentItem( first );
    view.show();
    appInstance->processEvents();

    TQKeyEvent down1( TQEvent::KeyPress, TQt::Key_Down, 0, TQt::ShiftButton );
    TQApplication::sendEvent( &view, &down1 );
    check( view.currentItem() == folder, "file-manager shift-down moves to displayed folder" );
    TQKeyEvent down2( TQEvent::KeyPress, TQt::Key_Down, 0, TQt::ShiftButton );
    TQApplication::sendEvent( &view, &down2 );
    check( view.currentItem() == last, "file-manager shift-down skips collapsed descendants" );
    check( !hidden->isSelected(), "file-manager shift range leaves hidden child unselected" );
}

int main( int argc, char **argv )
{
    TDEAboutData about( "tdelistviewselectiontest", "TDEListView selection test", "1" );
    TDECmdLineArgs::init( argc, argv, &about );
    TDEApplication app;
    appInstance = &app;
    testSelectAll( TDEListView::Multi );
    testSelectAll( TDEListView::Extended );
    testSelectAll( TDEListView::FileManager );
    testFilteredItemsAndSignals();
    testFlatListAndModes();
    testMouseShiftRange( TDEListView::Extended );
    testMouseShiftRange( TDEListView::FileManager );
    testMouseMultiToggle();
    testMouseMultiShiftDoesNotSelectRange();
    testHiddenSelectionContract();
    testCurrentItemHiddenNavigation();
    testReparentDuringSelectionSignal();
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::MoveWithinView );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::TransferView );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::MakeUnselectable );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::DetachItem );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::DestroyItem );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::ReenterSelectAll );
    testCallbacksDoNotLeakGuardState( SelectionReparentObserver::SelectCollapsedItem );
    testLargeListPlainClickFastPath();
    testFileManagerKeyboardRange();
    testCtrlA();

    if ( failures )
        std::cerr << failures << " selection test(s) failed" << std::endl;
    else
        std::cout << "all TDEListView selection tests passed" << std::endl;
    return failures ? 1 : 0;
}

#include "tdelistviewselectiontest.moc"
