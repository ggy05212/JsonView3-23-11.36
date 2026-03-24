#include "josnview.h"
#include "ui_josnview.h"
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QFileDialog>
#include <QRegularExpression>
#include <QSizeGrip>
#include <QDebug>
#include <functional>
#include <QTimer>
#include <QStyleFactory>
#include <QMenu>
josnview::josnview(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::josnview),
    m_structureData(nullptr)
{

    ui->setupUi(this);

    initTreeWidget();      // 初始化左侧模板树
    initDropArea();        // 初始化中间拖放编辑区
    initTreeCopy();        // 初始化右侧同步结构树
    initConnections();     // 初始化所有信号槽连接
    initJsonPreview();     // 初始化JSON预览框
}


/**
 * @brief 析构函数：释放UI和JSON结构数据
 */
josnview::~josnview()
{
    delete m_structureData;
    delete ui;
}


/**
 * @brief 解析带数组下标的名称，如 abc[123]
 * @param fullName 原始名称
 * @param outName 输出纯名称
 * @param outIndex 输出数组下标，无则为-1
 */
void josnview::parseNameIndex(const QString &fullName, QString &outName, int &outIndex)
{
    // 正则匹配：名称[数字]
    QRegularExpression re(R"((\w+)\[(\d+)\])");
    QRegularExpressionMatch match = re.match(fullName);
    if (match.hasMatch()) {
        outName = match.captured(1);
        outIndex = match.captured(2).toInt();
    } else {
        outName = fullName;
        outIndex = -1;
    }
}

/**
 * @brief 递归遍历QTreeWidgetItem，转为自定义JsonTreeNode结构
 * @param item 树节点
 * @return 构建好的JsonTreeNode
 */
JsonTreeNode* josnview::traverseTreeItem(QTreeWidgetItem* item)
{
    if (!item) return nullptr;

    JsonTreeNode* node = new JsonTreeNode();
    parseNameIndex(item->text(0), node->name, node->index);
    node->value = item->text(1);

    for (int i = 0; i < item->childCount(); ++i) {
        node->children.append(traverseTreeItem(item->child(i)));
    }
    return node;
}

/**
 * @brief 获取treeCopy的完整结构数据
 * @return 根节点
 */
JsonTreeNode* josnview::getTreeData()
{
    return traverseTreeItem(ui->treeCopy->invisibleRootItem());
}


/**
 * @brief 删除拖放区当前选中的节点，并同步结构
 */
void josnview::deleteSelectedItem()
{
    QTreeWidgetItem *item = ui->dropArea->currentItem();
    if (!item) return;
    delete item;
    syncDropToCopy();
}
/**
 * @brief 键盘事件：按Delete键删除选中节点
 * @param event 键盘事件
 */
void josnview::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) deleteSelectedItem();
}


/**
 * @brief 递归复制树：从dropArea复制到treeCopy
 * @param src 源节点
 * @param dst 目标节点
 */
void josnview::copyTree(QTreeWidgetItem *src, QTreeWidgetItem *dst)
{
    for (int i = 0; i < src->childCount(); i++) {
        QTreeWidgetItem *c = src->child(i);
        QTreeWidgetItem *n = new QTreeWidgetItem;

        // ✅ 从第1列取名称，第2列取数据（对应dropArea）
        n->setText(0, c->text(0));
        n->setText(1, c->text(1));

        n->setFlags(n->flags() | Qt::ItemIsEditable);
        dst->addChild(n);
        copyTree(c, n);
    }
}

/**
 * @brief 将dropArea内容同步到treeCopy，并重建JSON结构
 */
void josnview::syncDropToCopy()
{
    ui->treeCopy->clear();
    copyTree(ui->dropArea->invisibleRootItem(), ui->treeCopy->invisibleRootItem());

    if (m_structureData) {
        delete m_structureData;
        m_structureData = nullptr;
    }
    m_structureData = getTreeData();
    printDropAreaTree();        //打印调试
    updateJsonPreview();        //更新预览
}

/**
 * @brief 保存treeCopy编辑内容到结构，并更新JSON预览
 */
void josnview::saveTreeEditToStruct()
{
    if (m_structureData) {
        delete m_structureData;
        m_structureData = nullptr;
    }
    m_structureData = getTreeData();
    updateJsonPreview();
}

/**
 * @brief 解析byt节点，生成标准JSON对象
 */
QJsonObject josnview::parseBytNode(JsonTreeNode* bytRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["min"] = ""; obj["max"] = ""; obj["unit"] = "";
    obj["Offset"] = ""; obj["factor"] = ""; obj["switch_result"] = ""; obj["result"] = "";

    for (auto c : bytRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "min") obj["min"] = c->value;
        else if (c->name == "max") obj["max"] = c->value;
        else if (c->name == "unit") obj["unit"] = c->value;
        else if (c->name == "Offset") obj["Offset"] = c->value;
        else if (c->name == "factor") obj["factor"] = c->value;
        else if (c->name == "switch_result") obj["switch_result"] = c->value;
        else if (c->name == "result") obj["result"] = c->value;
    }
    return obj;
}

/**
 * @brief 解析Message子节点，生成JSON对象
 */
QJsonObject josnview::parseMessageNode(JsonTreeNode* msgRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["min"] = ""; obj["max"] = ""; obj["unit"] = "";
    obj["Offset"] = ""; obj["factor"] = ""; obj["switch_result"] = ""; obj["result"] = "";

    for (auto c : msgRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "min") obj["min"] = c->value;
        else if (c->name == "max") obj["max"] = c->value;
        else if (c->name == "unit") obj["unit"] = c->value;
        else if (c->name == "Offset") obj["Offset"] = c->value;
        else if (c->name == "factor") obj["factor"] = c->value;
        else if (c->name == "switch_result") obj["switch_result"] = c->value;
        else if (c->name == "result") obj["result"] = c->value;
    }
    return obj;
}

/**
 * @brief 解析bit节点，包含子节点Message数组
 */
QJsonObject josnview::parseBitNode(JsonTreeNode* bitRoot)
{
    QJsonObject obj;
    obj["name"] = ""; obj["bit_start"] = 0; obj["bit_length"] = 0;
    QJsonArray msgArr;

    // Message 只保留有效数据，去掉空{ }
    QList<JsonTreeNode*> msgNodes;
    for (auto c : bitRoot->children) if (c->name == "Message") msgNodes << c;
    for (auto n : msgNodes) msgArr.append(parseMessageNode(n));

    for (auto c : bitRoot->children) {
        if (c->name == "name") obj["name"] = c->value;
        else if (c->name == "bit_start") obj["bit_start"] = c->value.toInt();
        else if (c->name == "bit_length") obj["bit_length"] = c->value.toInt();
    }

    obj["Message"] = msgArr;
    return obj;
}

/**
 * @brief 解析data节点，包含byt和bit子结构
 */
QJsonObject josnview::parseDataNode(JsonTreeNode* dataRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["name"] = ""; obj["dataType"] = "";
    obj["start"] = 0; obj["length"] = 0; obj["switch_bytbit"] = 0;

    // byt 只保留有效数据，去掉空{ }
    QList<JsonTreeNode*> bytNodes;
    for (auto c : dataRoot->children) if (c->name == "byt") bytNodes << c;
    QJsonArray bytArr;
    for (auto n : bytNodes) bytArr.append(parseBytNode(n));

    // bit 只保留有效数据，去掉空{ }
    QList<JsonTreeNode*> bitNodes;
    for (auto c : dataRoot->children) if (c->name == "bit") bitNodes << c;
    QJsonArray bitArr;
    for (auto n : bitNodes) bitArr.append(parseBitNode(n));

    for (auto c : dataRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "name") obj["name"] = c->value;
        else if (c->name == "dataType") obj["dataType"] = c->value;
        else if (c->name == "start") obj["start"] = c->value.toInt();
        else if (c->name == "length") obj["length"] = c->value.toInt();
        else if (c->name == "switch_bytbit") obj["switch_bytbit"] = c->value.toInt();
    }

    obj["byt"] = bytArr;
    obj["bit"] = bitArr;
    return obj;
}

/**
 * @brief 构建最终标准JSON文档（与保存文件一致）
 * @return 格式化的JSON文档
 */
QJsonDocument josnview::buildCorrectJson()
{
    QJsonObject root;
    if (!m_structureData) return QJsonDocument(root);

    QString id, name;
    for (auto c : m_structureData->children) {
        if (c->name == "id") id = c->value;
        if (c->name == "name") name = c->value;
    }
    root["id"] = id;
    root["name"] = name;

    // data 只保留有效数据，去掉空{ }
    QList<JsonTreeNode*> dataNodes;
    for (auto c : m_structureData->children) {
        if (c->name == "data") dataNodes << c;
    }

    QJsonArray dataArr;
    for (auto n : dataNodes) dataArr.append(parseDataNode(n));

    root["data"] = dataArr;
    return QJsonDocument(root);
}

/**
 * @brief 保存当前结构到JSON文件
 */
void josnview::saveToJsonFile()
{
    if (!m_structureData) return;
    QString path = QFileDialog::getSaveFileName(this, "保存JSON", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    QFile f(path);
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        f.write(buildCorrectJson().toJson(QJsonDocument::Indented));
        f.close();
    }
}


/**
 * @brief 更新JSON预览框显示内容
 */
void josnview::updateJsonPreview()
{
    if (!m_structureData) {
        ui->jsonPreviewEdit->setPlainText("{}");
        return;
    }

    // 获取最终标准JSON字符串（和保存文件完全一致）
    QJsonDocument doc = buildCorrectJson();
    QString jsonStr = doc.toJson(QJsonDocument::Indented);

    // 显示到预览控件
    ui->jsonPreviewEdit->setPlainText(jsonStr);
}

/**
 * @brief 初始化左侧模板树：基础信息、data、byt、bit等可拖拽节点
 */
void josnview::initTreeWidget()
{
    ui->treeWidget->setColumnCount(1);
    ui->treeWidget->setHeaderLabels({"名称"});
    ui->treeWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->treeWidget->setDragEnabled(true);
    ui->treeWidget->setDragDropMode(QAbstractItemView::DragOnly);
    ui->treeWidget->setDefaultDropAction(Qt::CopyAction);
    ui->treeWidget->setAlternatingRowColors(true);
    ui->treeWidget->header()->setSectionResizeMode(QHeaderView::Stretch);

    // ================== 样式表：凸起效果 + 行高 ==================
    ui->treeWidget->setStyleSheet(R"(
                                  QTreeWidget::item {
                                  border-right: 1px solid #d0d0d0;
                                  height: 28px;
                                  }

                                  /* -------------------- 父节点（有子节点） -------------------- */
                                  QTreeWidget::item:has-children {
                                  background: #E8F0F6;        /* 凸起背景 */
                                  border: 1px solid #B0C4DE;  /* 凸起边框 */
                                  border-radius: 3px;
                                  margin: 2px;
                                  font-weight: bold;
                                  }
                                  /* 父节点选中色：#3B566A */
                                  QTreeWidget::item:has-children:selected {
                                  background: #3B566A;
                                  color: white;
                                  border: 1px solid #3B566A;
                                  }

                                  /* -------------------- 子节点（无子女） -------------------- */
                                  QTreeWidget::item:!has-children {
                                  background: transparent;    /* 普通透明 */
                                  border: none;
                                  margin: 0px;
                                  font-weight: normal;
                                  }
                                  /* 子节点选中色：系统默认浅蓝色（不会变成3B566A） */
                                  QTreeWidget::item:!has-children:selected {
                                  background: #69a1f7;        /* 子节点选中颜色（可自己改） */
                                  color: white;
                                  }

                                  QHeaderView::section {
                                  border: 1px solid #d0d0d0;
                                  }
                                  )");

    // ================== 父节点：居中 ==================
    auto setParentCenter = [](QTreeWidgetItem *item) {
        item->setTextAlignment(0, Qt::AlignCenter);
    };

    // ================== 【新增】创建公共父节点 ==================
    QTreeWidgetItem *basicInfo = new QTreeWidgetItem(ui->treeWidget, {"基础信息"});
    setParentCenter(basicInfo);

    // ================== 把 id 和 name 放到 基础信息 下面 ==================
    QTreeWidgetItem *id     = new QTreeWidgetItem(basicInfo, {"id"});
    setParentCenter(id);

    QTreeWidgetItem *name   = new QTreeWidgetItem(basicInfo, {"name"});
    setParentCenter(name);

    // ================== 以下保持不变 ==================
    QTreeWidgetItem *data   = new QTreeWidgetItem(ui->treeWidget, {"data"});
    setParentCenter(data);

    QTreeWidgetItem *byt = new QTreeWidgetItem(ui->treeWidget, {"byt"});
    setParentCenter(byt);

    QTreeWidgetItem *bit = new QTreeWidgetItem(ui->treeWidget, {"bit"});
    setParentCenter(bit);

    // ================== 子节点：默认左对齐，不设置 ==================
    new QTreeWidgetItem(data, {"code"});
    new QTreeWidgetItem(data, {"name"});
    new QTreeWidgetItem(data, {"dataType"});
    new QTreeWidgetItem(data, {"start"});
    new QTreeWidgetItem(data, {"length"});
    new QTreeWidgetItem(data, {"switch_bytbit"});

    new QTreeWidgetItem(byt, {"code"});
    new QTreeWidgetItem(byt, {"min"});
    new QTreeWidgetItem(byt, {"max"});
    new QTreeWidgetItem(byt, {"unit"});
    new QTreeWidgetItem(byt, {"Offset"});
    new QTreeWidgetItem(byt, {"factor"});
    new QTreeWidgetItem(byt, {"switch_result"});
    new QTreeWidgetItem(byt, {"result"});

    new QTreeWidgetItem(bit, {"name"});
    new QTreeWidgetItem(bit, {"bit_start"});
    new QTreeWidgetItem(bit, {"bit_length"});

    QTreeWidgetItem *msg = new QTreeWidgetItem(bit, {"Message"});
    new QTreeWidgetItem(msg, {"code"});
    new QTreeWidgetItem(msg, {"min"});
    new QTreeWidgetItem(msg, {"max"});
    new QTreeWidgetItem(msg, {"unit"});
    new QTreeWidgetItem(msg, {"Offset"});
    new QTreeWidgetItem(msg, {"factor"});
    new QTreeWidgetItem(msg, {"switch_result"});
    new QTreeWidgetItem(msg, {"result"});

    ui->treeWidget->expandAll();
}

/**
 * @brief 初始化中间拖放编辑区：3列（序号、名称、数据）
 */
void josnview::initDropArea()
{
    // ✅ 3列：序号 + 名称 + 数据
    ui->dropArea->setColumnCount(2);
    ui->dropArea->setHeaderLabels({ "名称", "数据" });



    ui->dropArea->setAlternatingRowColors(true);
    ui->dropArea->header()->setSectionResizeMode(QHeaderView::Stretch);
    ui->dropArea->setEditTriggers(QTreeWidget::DoubleClicked | QTreeWidget::EditKeyPressed);

    ui->dropArea->setStyleSheet(R"(
                                QTreeWidget::item { border-right: 1px solid #d0d0d0; }
                                QHeaderView::section { border: 1px solid #d0d0d0; }
                                QTreeWidget::item:selected { color: white; background: #3B566A; }
                                )");
    ui->dropArea->setStyle(QStyleFactory::create("windows"));

    // 开启右键菜单
    ui->dropArea->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->dropArea, &QTreeWidget::customContextMenuRequested,
            this, &josnview::onDropAreaCustomContextMenu);

}

// 右键菜单（直接调用删除函数）
void josnview::onDropAreaCustomContextMenu(const QPoint &pos)
{
    QTreeWidgetItem *item = ui->dropArea->itemAt(pos);
    if (!item) return;

    // 选中当前右键节点 → 让你的 deleteSelectedItem 能找到它
    ui->dropArea->setCurrentItem(item);

    QMenu menu(this);
    QAction *delAct = menu.addAction("递归删除节点");

    connect(delAct, &QAction::triggered, this, &josnview::deleteSelectedItem);

    menu.exec(ui->dropArea->viewport()->mapToGlobal(pos));
}



// 3. 初始化复制同步树
void josnview::initTreeCopy()
{
    ui->treeCopy->setColumnCount(2);
    ui->treeCopy->setHeaderLabels({"名称", "值"});
    ui->treeCopy->setAlternatingRowColors(true);
    ui->treeCopy->header()->setSectionResizeMode(QHeaderView::Stretch);
    ui->treeCopy->setEditTriggers(QTreeWidget::DoubleClicked | QTreeWidget::EditKeyPressed);
    ui->treeCopy->setStyleSheet(R"(
                                QTreeWidget::item { border-right: 1px solid #d0d0d0; }
                                QHeaderView::section { border: 1px solid #d0d0d0; }
                                QTreeWidget::item:selected { color: white; background: #3B566A; }
                                )");
}

/**
 * @brief 绑定所有信号槽：编辑、拖放、删除、保存等
 */
void josnview::initConnections()
{
    // 拖放区变化 → 同步右侧树
    connect(ui->dropArea, &QTreeWidget::itemChanged, this, &josnview::syncDropToCopy);

    // 右侧树编辑 → 保存到结构
    connect(ui->treeCopy, &QTreeWidget::itemChanged, this, &josnview::saveTreeEditToStruct);

    // 保存按钮 → 导出JSON
    connect(ui->pushButton, &QPushButton::clicked, this, &josnview::saveToJsonFile);

    // 拖放完成 → 同步 + 刷新序号
    connect(ui->dropArea, &DropTreeWidget::itemDropped, this, &josnview::syncDropToCopy);
    connect(ui->dropArea, &DropTreeWidget::itemDropped, this, &josnview::updateDropAreaIndex);

    // 选中同步：dropArea ↔ treeCopy
    connect(ui->dropArea, &QTreeWidget::itemSelectionChanged, this, &josnview::syncDropSelectionToCopy);

    // 右侧树编辑 → 同步回拖放区
    connect(ui->treeCopy, &QTreeWidget::itemChanged, this, &josnview::onTreeCopyItemChanged);
}



/**
 * @brief 右侧treeCopy编辑后，同步值到中间dropArea
 */
void josnview::onTreeCopyItemChanged(QTreeWidgetItem *item, int column)
{
    if (!item || column != 1) return; // 只处理“值”列

    // 1. 同步新值到 dropArea
    QString targetName = item->text(0);   // 名称
    QString newValue = item->text(1);     // 新数据

    std::function<QTreeWidgetItem*(QTreeWidgetItem*)> findNode;
    findNode = [&](QTreeWidgetItem *root) -> QTreeWidgetItem* {
        if (!root) return nullptr;
        if (root->text(0) == targetName) {  // ✅ 匹配第0列名称
            return root;
        }
        for (int i = 0; i < root->childCount(); ++i) {
            auto res = findNode(root->child(i));
            if (res) return res;
        }
        return nullptr;
    };

    QTreeWidgetItem *dropItem = findNode(ui->dropArea->invisibleRootItem());
    if (dropItem) {
        dropItem->setText(1, newValue);   // ✅ 写回第1列数据
    }

    // 2. 保存到结构体
    saveTreeEditToStruct();
}

/**
 * @brief 初始化JSON预览框：只读、等宽字体
 */
void josnview::initJsonPreview()
{
    ui->jsonPreviewEdit->setReadOnly(true);
    ui->jsonPreviewEdit->setStyleSheet("background-color:#f5f5f5; font-family:Consolas; font-size:12px;");
    updateJsonPreview();
}



/**
 * @brief 递归打印树形结构（调试用）
 */
void josnview::printTreeItem(QTreeWidgetItem *item, const QString &prefix, bool isLastChild)
{
    if (!item) return;

    QString branch = isLastChild ? "└── " : "├── ";

    // ===================== 修复这里 =====================
    QString name = item->text(0);   // 名称在第 1 列
    QString value = item->text(1);  // 值在第 2 列

    qDebug() << prefix + branch + QString("[%1]  =  %2").arg(name).arg(value);

    int childCount = item->childCount();
    for (int i = 0; i < childCount; ++i) {
        bool last = (i == childCount - 1);
        QString newPrefix = prefix + (isLastChild ? "    " : "│   ");
        printTreeItem(item->child(i), newPrefix, last);
    }
}


// 打印【拖放区域 dropArea】完整树形结构
void josnview::printDropAreaTree()
{
    qDebug() << "\n==================== 打印 DropArea 树形结构 ====================";
    QTreeWidgetItem *root = ui->dropArea->invisibleRootItem();
    int childCount = root->childCount();
    for (int i = 0; i < childCount; ++i) {
        printTreeItem(root->child(i), "", (i == childCount - 1));
    }
    qDebug() << "=================================================================\n";
}

// 打印【复制同步树 treeCopy】完整树形结构
void josnview::printTreeCopyTree()
{
    qDebug() << "\n==================== 打印 TreeCopy 树形结构 =====================";
    QTreeWidgetItem *root = ui->treeCopy->invisibleRootItem();
    int childCount = root->childCount();
    for (int i = 0; i < childCount; ++i) {
        printTreeItem(root->child(i), "", (i == childCount - 1));
    }
    qDebug() << "=================================================================\n";
}

// 递归给所有节点（顶层 + 子节点）生成连续序号
void josnview::updateDropAreaIndex()
{
    // 从根节点开始，行号从 1 开始
    int row = 1;
    QTreeWidgetItem *root = ui->dropArea->invisibleRootItem();
    for (int i = 0; i < root->childCount(); i++) {
        updateItemIndexRecursive(root->child(i), row);
    }
}

// 递归辅助函数：给每个节点设置序号
void josnview::updateItemIndexRecursive(QTreeWidgetItem *item, int &row)
{
    if (!item) return;

    // 设置当前节点序号
    item->setText(0, QString::number(row++));

    // 递归处理所有子节点
    for (int i = 0; i < item->childCount(); i++) {
        updateItemIndexRecursive(item->child(i), row);
    }
}

/**
 * @brief 同步选中状态：dropArea选中 → treeCopy自动选中对应项
 */
void josnview::syncDropSelectionToCopy()
{
    ui->treeCopy->clearSelection();

    QList<QTreeWidgetItem *> dropSelected = ui->dropArea->selectedItems();
    if (dropSelected.isEmpty()) return;

    // 定义递归查找辅助函数
    std::function<QTreeWidgetItem*(QTreeWidgetItem*, QTreeWidgetItem*)> findMatchItem;
    findMatchItem = [&](QTreeWidgetItem *src, QTreeWidgetItem *dst) -> QTreeWidgetItem* {
        if (!src || !dst) return nullptr;

        // 名称匹配：drop第1列 == copy第0列
        if (dst->text(0) == src->text(1)) {
            return dst;
        }

        for (int i = 0; i < dst->childCount(); ++i) {
            QTreeWidgetItem* ret = findMatchItem(src, dst->child(i));
            if (ret) return ret;
        }
        return nullptr;
    };

    for (auto srcItem : dropSelected) {
        QTreeWidgetItem *match = findMatchItem(srcItem, ui->treeCopy->invisibleRootItem());
        if (match) {
            match->setSelected(true);
            ui->treeCopy->scrollToItem(match);
        }
    }
}
