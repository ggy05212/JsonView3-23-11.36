#include "droptreewidget.h"
#include <QDropEvent>
#include <QTreeWidgetItem>

DropTreeWidget::DropTreeWidget(QWidget *parent)
    : QTreeWidget(parent)
{
    setAcceptDrops(true);
    setDragEnabled(false);
    setDragDropMode(QAbstractItemView::DropOnly);
    setDefaultDropAction(Qt::CopyAction);
}



// 🔥 修复：3列结构（序号、名称、数据）
void DropTreeWidget::addItemRecursive(QTreeWidgetItem *src, QTreeWidgetItem *parent, int index)
{
    if (!src) return;

    QTreeWidgetItem *item = new QTreeWidgetItem();
    item->setText(1, src->text(0));  // 名称 → 第1列
    item->setText(2, "");            // 数据 → 第2列
    item->setFlags(item->flags() | Qt::ItemIsEditable);

    if (parent) {
        parent->insertChild(index, item);
    } else {
        insertTopLevelItem(index, item);
    }

    for (int i = 0; i < src->childCount(); ++i) {
        addItemRecursive(src->child(i), item, i);
    }
}

void DropTreeWidget::dropEvent(QDropEvent *event)
{
    QTreeWidget *source = qobject_cast<QTreeWidget*>(event->source());
    if (!source || source->objectName() != "treeWidget") {
        event->ignore();
        return;
    }

    QList<QTreeWidgetItem*> srcItems = source->selectedItems();
    if (srcItems.isEmpty()) {
        event->ignore();
        return;
    }

    QTreeWidgetItem *targetItem = itemAt(event->pos());
    DropIndicatorPosition pos = dropIndicatorPosition();

    int baseIndex = 0;
    QTreeWidgetItem *parentItem = nullptr;

    if (targetItem) {
        parentItem = targetItem->parent();
        baseIndex = parentItem ? parentItem->indexOfChild(targetItem)
                               : indexOfTopLevelItem(targetItem);

        switch (pos) {
        case AboveItem:      baseIndex += 0; break;
        case BelowItem:      baseIndex += 1; break;
        case OnItem:         parentItem = targetItem; baseIndex = 0; break;
        case OnViewport:     parentItem = nullptr; baseIndex = topLevelItemCount(); break;
        }
    } else {
        baseIndex = topLevelItemCount();
    }

    int currentIndex = baseIndex;
    for (auto srcItem : srcItems) {
        addItemRecursive(srcItem, parentItem, currentIndex);
        if (pos != OnItem) currentIndex++;
    }

    emit itemDropped();
    event->acceptProposedAction();
    expandAll();

}
