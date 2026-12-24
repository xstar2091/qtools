import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Layouts

// 由 WPF MainWindow.xaml 逐项翻译：无边框透明窗口 + 自定义标题栏 + 三列图片网格
ApplicationWindow {
    id: window

    // WPF: Title="tags" Height="530" Width="800" AllowsTransparency WindowStyle=None Background=Transparent
    width: 800
    height: 530
    visible: true
    title: qsTr("tags")
    color: "transparent"
    flags: Qt.Window | Qt.FramelessWindowHint

    // ---------------- 内联组件：标题栏图标按钮 ----------------
    // 对应 WPF 中每个 Button 的 ControlTemplate：透明背景 + 图标 + 悬停变色
    component ToolButton: Rectangle {
        id: toolButton

        property color hoverColor: "#808080"
        signal clicked()

        implicitWidth: implicitHeight
        color: mouseArea.containsMouse ? hoverColor : "transparent"

        // 图标容器：用法里的子项坐标以按钮左上角为原点，等价于 WPF 模板里的 Grid
        default property alias content: iconLayer.data

        MouseArea {
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.LeftButton
            onClicked: toolButton.clicked()
        }

        Item {
            id: iconLayer
            anchors.fill: parent
        }
    }

    // ---------------- 内联组件：汉堡菜单项 ----------------
    // 对应 WPF Popup 里的 Button，IsEnabled=False 时置灰且不可点
    component PopupMenuEntry: Rectangle {
        id: entry

        property string label
        signal clicked()

        implicitWidth: 90
        implicitHeight: 24
        radius: 2
        color: (entry.enabled && mouseArea.containsMouse) ? "#e5e5e5" : "transparent"

        Text {
            anchors.centerIn: parent
            text: entry.label
            font.pixelSize: 12
            color: entry.enabled ? "black" : "#a0a0a0"
        }

        MouseArea {
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            enabled: entry.enabled
            onClicked: entry.clicked()
        }
    }

    // ---------------- 新建数据文件对话框 ----------------
    // 对应 WPF menuCreateNewDatabase_Click：只允许选择 .tags 文件，默认名 db.tags
    FileDialog {
        id: createDatabaseDialog
        title: qsTr("新建数据文件")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "tags"
        nameFilters: [qsTr("数据文件 (*.tags)")]
        // 覆盖提示改由下面的自定义弹窗负责，关闭原生确认
        options: FileDialog.DontConfirmOverwrite
        currentFile: defaultCreateFile

        onAccepted: {
            if (fileHelper.fileExists(selectedFile)) {
                databaseExistsDialog.open()
                return
            }
            //todo: 新建即可
        }
    }

    // 选中的文件已存在时的提示
    MessageDialog {
        id: databaseExistsDialog
        title: qsTr("新建失败")
        text: qsTr("数据文件已经存在，不能重复创建")
    }

    // ---------------- 打开数据文件对话框 ----------------
    // 对应 WPF menuOpenDatabase_Click：只允许选择 .tags 文件，默认名 db.tags
    FileDialog {
        id: openDatabaseDialog
        title: qsTr("打开数据文件")
        fileMode: FileDialog.OpenFile
        defaultSuffix: "tags"
        nameFilters: [qsTr("数据文件 (*.tags)")]
        currentFile: defaultCreateFile

        onAccepted: {
            if (fileHelper.fileExists(selectedFile)) {
                databaseController.openDatabase(selectedFile)
                return
            }
            databaseMissingDialog.open()
        }
    }

    // 选中的文件不存在时的提示
    MessageDialog {
        id: databaseMissingDialog
        title: qsTr("打开失败")
        text: qsTr("数据文件不存在，无法打开")
    }

    // WPF: StackPanel Margin=10 Background=White + DropShadowEffect
    // TODO: DropShadowEffect 未翻译，如需阴影可在此 Rectangle 上启用 layer + MultiEffect
    Rectangle {
        id: rootFrame
        anchors.fill: parent
        anchors.margins: 10
        color: "white"

        // ---------------- 标题栏 ----------------
        Rectangle {
            id: gridTitleBar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 30
            color: "#edf5f9"

            // 对应 WPF gridTitleBar_MouseLeftButtonDown：按住标题栏拖动窗口
            MouseArea {
                id: titleBarDrag
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton

                property real pressScreenX: 0
                property real pressScreenY: 0
                property real windowX: 0
                property real windowY: 0

                onPressed: (mouse) => {
                    pressScreenX = mouse.screenX
                    pressScreenY = mouse.screenY
                    windowX = window.x
                    windowY = window.y
                }
                onPositionChanged: (mouse) => {
                    window.x = windowX + (mouse.screenX - pressScreenX)
                    window.y = windowY + (mouse.screenY - pressScreenY)
                }
                // TODO: 双击标题栏切换最大化（WPF 中由 gridTitleBar_MouseLeftButtonDown 内部处理）
            }

            RowLayout {
                anchors.fill: parent
                spacing: 0

                // 左侧：汉堡菜单 / 过滤 / 搜索
                Row {
                    Layout.alignment: Qt.AlignLeft | Qt.AlignVCenter
                    spacing: 0

                    // 汉堡菜单（width 绑定自身 ActualHeight）
                    ToolButton {
                        id: mainMenu
                        width: gridTitleBar.height
                        height: gridTitleBar.height

                        // WPF 中 IsOpen 绑定 IsClicked，点击外部关闭由 StaysOpen=False 实现
                        onClicked: mainMenuPopup.open()

                        Column {
                            anchors.centerIn: parent
                            spacing: 3
                            Repeater {
                                model: 3
                                Rectangle {
                                    width: 16
                                    height: 2
                                    color: "black"
                                }
                            }
                        }
                    }

                    // 过滤按钮：空心圆
                    ToolButton {
                        id: btnFilter
                        width: gridTitleBar.height
                        height: gridTitleBar.height
                        enabled: false

                        Rectangle {
                            anchors.centerIn: parent
                            width: 15
                            height: 15
                            radius: width / 2
                            color: "transparent"
                            border.width: 2
                            border.color: "black"
                        }

                        onClicked: {
                            // TODO: 对应 WPF btnFilter_Click
                        }
                    }

                    // 搜索按钮：空心圆 + 斜手柄
                    ToolButton {
                        id: btnSearch
                        width: gridTitleBar.height
                        height: gridTitleBar.height
                        enabled: false

                        Item {
                            anchors.centerIn: parent
                            width: 30
                            height: 30

                            Rectangle {
                                x: 7
                                y: 7
                                width: 15
                                height: 15
                                radius: width / 2
                                color: "transparent"
                                border.width: 2
                                border.color: "black"
                            }

                            Rectangle {
                                x: 21
                                y: 19
                                width: 8
                                height: 2
                                color: "black"
                                transform: Rotation {
                                    origin.x: 0
                                    origin.y: 1
                                    angle: 33
                                }
                            }
                        }

                        onClicked: {
                            // TODO: 对应 WPF btnSearch_Click
                        }
                    }
                }

                // 标题
                Label {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: qsTr("tags - 2.0.0 build6")
                }

                // 右侧：最小化 / 最大化 / 关闭
                Row {
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                    spacing: 5

                    // 最小化：一条横线
                    ToolButton {
                        id: btnMinBox
                        width: gridTitleBar.height
                        height: gridTitleBar.height
                        hoverColor: "#e3ecef"

                        Rectangle {
                            anchors.centerIn: parent
                            width: 10
                            height: 1
                            color: "black"
                        }

                        onClicked: window.showMinimized()   // WPF btnMinBox_Click
                    }

                    // 最大化：空心方框
                    ToolButton {
                        id: btnMaxBox
                        width: gridTitleBar.height
                        height: gridTitleBar.height
                        hoverColor: "#e3ecef"

                        Rectangle {
                            anchors.centerIn: parent
                            width: 10
                            height: 10
                            color: "transparent"
                            border.width: 1
                            border.color: "black"
                        }

                        // WPF btnMaxBox_Click：在最大化与还原之间切换
                        onClicked: window.visibility === Window.Maximized
                                   ? window.showNormal()
                                   : window.showMaximized()
                    }

                    // 关闭：两条交叉斜线
                    ToolButton {
                        id: btnCloseBox
                        width: gridTitleBar.height
                        height: gridTitleBar.height
                        hoverColor: "#c42b1c"

                        Item {
                            anchors.centerIn: parent
                            width: 10
                            height: 10

                            Rectangle {
                                anchors.centerIn: parent
                                width: 13
                                height: 1
                                color: "black"
                                rotation: 45
                            }
                            Rectangle {
                                anchors.centerIn: parent
                                width: 13
                                height: 1
                                color: "black"
                                rotation: -45
                            }
                        }

                        onClicked: window.close()   // WPF btnCloseBox_Click
                    }
                }
            }

            // 汉堡菜单弹出层（WPF: Width=100 Placement=Bottom PlacementTarget=mainMenu StaysOpen=False）
            Popup {
                id: mainMenuPopup
                width: 100
                padding: 5
                closePolicy: Popup.CloseOnPressOutside
                x: mainMenu.mapToItem(gridTitleBar, 0, 0).x
                y: gridTitleBar.height

                background: Rectangle {
                    color: "white"
                    border.width: 1
                    border.color: "black"
                    radius: 2
                }

                contentItem: Column {
                    spacing: 4

                    PopupMenuEntry {
                        label: qsTr("创建")
                        width: parent.width
                        onClicked: {
                            mainMenuPopup.close()
                            createDatabaseDialog.open()
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("打开")
                        width: parent.width
                        onClicked: {
                            mainMenuPopup.close()
                            openDatabaseDialog.open()
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("标签")
                        width: parent.width
                        enabled: false
                        onClicked: {
                            // TODO: 对应 WPF menuManageTags_Click
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("文件")
                        width: parent.width
                        enabled: false
                        onClicked: {
                            // TODO: 对应 WPF menuManageFiles_Click
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("修改")
                        width: parent.width
                        enabled: false
                        onClicked: {
                            // TODO: 对应 WPF menuUpdateFiles_Click
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("选择")
                        width: parent.width
                        enabled: false
                        onClicked: {
                            // TODO: 对应 WPF menuSelectFiles_Click
                        }
                    }

                    PopupMenuEntry {
                        label: qsTr("更多")
                        width: parent.width
                        enabled: false
                        onClicked: {
                            // TODO: 对应 WPF menuFileImageShow_Click
                        }
                    }
                }
            }
        }

        // ---------------- 客户区 ----------------
        // WPF: ListBox + UniformGrid Columns="3" → QML: GridView 三列等宽
        Rectangle {
            id: contentArea
            anchors.top: gridTitleBar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            color: "white"

            GridView {
                id: lbMainPanel
                anchors.fill: parent
                clip: true
                focus: true

                // UniformGrid Columns="3" 的等价写法：等分成三列
                cellWidth: Math.floor(width / 3)
                cellHeight: Math.floor(cellWidth * 9 / 16) + 18   // 16:9 封面 + 名称

                // 数据来自 AlbumListModel，coverUrl 已按 .tags 文件所在目录解析成本地路径
                model: albumModel

                // 选中高亮（对应 WPF ListBox 的选中态）
                highlight: Rectangle {
                    color: "#e3ecef"
                    border.width: 1
                    border.color: "#0a84ff"
                }
                highlightMoveDuration: 0

                // TODO: 对应 WPF lbMainPanel_SelectionChanged
                onCurrentIndexChanged: {
                }

                // TODO: 对应 WPF lbMainPanel_KeyUp
                Keys.onReleased: (event) => {
                    event.accepted = false
                }

                // WPF ItemTemplate：竖向 StackPanel —— 封面 + 名称
                delegate: Item {
                    id: cell
                    required property int index
                    required property string name
                    required property string serial
                    required property url coverUrl

                    width: lbMainPanel.cellWidth
                    height: lbMainPanel.cellHeight

                    Column {
                        anchors.top: parent.top
                        anchors.left: parent.left
                        anchors.right: parent.right
                        spacing: 0

                        Image {
                            id: thumbnail
                            width: parent.width
                            height: width * 9 / 16
                            source: cell.coverUrl
                            asynchronous: true
                            cache: true
                            fillMode: Image.PreserveAspectFit
                        }

                        Text {
                            width: parent.width
                            height: 18
                            // 名称 + 一个空格 + serial
                            text: cell.name + " " + cell.serial
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                    }

                    MouseArea {
                        anchors.fill: parent

                        onClicked: lbMainPanel.currentIndex = cell.index

                        // TODO: 对应 WPF lbMainPanel_PreviewMouseDoubleClick
                        onDoubleClicked: (mouse) => {
                        }
                        // TODO: 对应 WPF lbMainPanel_PreviewMouseLeftButtonUp
                        onReleased: (mouse) => {
                        }
                    }
                }
            }
        }
    }
}
