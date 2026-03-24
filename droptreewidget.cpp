#include "droptreewidget.h"
#include <QDropEvent>
#include <QTreeWidgetItem>

/**
 * @brief 构造函数：初始化拖放树控件为【只接收拖入，不允许自身拖拽】
 * @param parent 父控件
 */
DropTreeWidget::DropTreeWidget(QWidget *parent)
    : QTreeWidget(parent)
{
    setAcceptDrops(true);
    setDragEnabled(false);
    setDragDropMode(QAbstractItemView::DropOnly);
    setDefaultDropAction(Qt::CopyAction);
}



/**
 * @brief 递归复制节点：从左侧模板树 → 中间拖放区（3列结构）
 * @param src 源节点（来自左侧 treeWidget）
 * @param parent 父节点（在 dropArea 中的父节点）
 * @param index 插入位置索引
 */
// 递归添加节点：适配 dropArea 2列结构
void DropTreeWidget::addItemRecursive(QTreeWidgetItem *src, QTreeWidgetItem *parent, int index)
{
    if (!src) return;

    QTreeWidgetItem *item = new QTreeWidgetItem();
       item->setExpanded(true);
    item->setText(0, src->text(0));  // ✅ 第0列：名称
    item->setText(1, "");            // ✅ 第1列：数据（默认为空）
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
