#include "main_window.h"

#include "windows_helpers.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <iostream>

namespace XivInputStandalone
{

    MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
    {
        setWindowTitle("XInputStandalone");
        resize(800, 600); // Set initial size
        show();           // Make it visible
        
        createUI();
        createToolbar();

        windowsTimer.setInterval(5000); // 5s
        connect(&windowsTimer, &QTimer::timeout, this, [this]()
                { updateLists(); });
        windowsTimer.start();
        updateLists();
    }

    MainWindow::~MainWindow() = default;

    void MainWindow::createToolbar()
    {
        // Create a "File" menu in the menu bar
        QMenu *fileMenu = menuBar()->addMenu("&File");

        // Create a "Quit" action
        QAction *quitAction = new QAction("Quit", this);
        quitAction->setShortcut(QKeySequence::Quit); // Typically Ctrl+Q or Cmd+Q
        quitAction->setStatusTip("Exit the application");

        // Connect the quit action to the app's quit slot
        connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

        // Add the action to the File menu
        fileMenu->addAction(quitAction);
    }

    void MainWindow::createUI()
    {
        // A central widget is always needed for QMainWindow
        QWidget *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        // --- Layouts ---
        QVBoxLayout *topLevelLayout = new QVBoxLayout(centralWidget);
        QHBoxLayout *mainHorizontalLayout = new QHBoxLayout();
        QVBoxLayout *rightStackedLayout = new QVBoxLayout();

        // --- UI Elements ---
        activeWindowLabel = new QLabel("<b>Active Window:</b>");

        QListWidget *leftList = new QListWidget();
        qInclusionList = new QListWidget();
        qKnownWindowList = new QListWidget();

        // --- Create ONLY the necessary buttons ---
        QPushButton *removeInclusionButton = new QPushButton("-");
        QPushButton *addWindowButton = new QPushButton("+");

        connect(removeInclusionButton, &QPushButton::clicked, this, &MainWindow::qRemoveInclustionButton);
        connect(addWindowButton, &QPushButton::clicked, this, &MainWindow::qAddInclustionButton);

        // Set a fixed size for the buttons
        removeInclusionButton->setFixedSize(25, 25);
        addWindowButton->setFixedSize(25, 25);

        // --- Assemble the Layouts ---

        // 1. Create a layout for the inclusion list and its "-" button
        QHBoxLayout *inclusionLayout = new QHBoxLayout();
        inclusionLayout->addWidget(qInclusionList);
        inclusionLayout->addWidget(removeInclusionButton);

        // 2. Create a layout for the available windows list and its "+" button
        QHBoxLayout *windowListLayout = new QHBoxLayout();
        windowListLayout->addWidget(qKnownWindowList);
        windowListLayout->addWidget(addWindowButton); 

        // 3. Build the right-side stacked layout
        rightStackedLayout->addWidget(new QLabel("Inclusion List:"));
        rightStackedLayout->addLayout(inclusionLayout);
        rightStackedLayout->addWidget(new QLabel("Available Windows:"));
        rightStackedLayout->addLayout(windowListLayout);

        // 4. Build the main horizontal layout
        mainHorizontalLayout->addWidget(leftList);
        mainHorizontalLayout->addLayout(rightStackedLayout);

        // 5. Build the top-level layout for the whole window
        topLevelLayout->addWidget(activeWindowLabel);
        topLevelLayout->addLayout(mainHorizontalLayout);
    }

    void MainWindow::addInclusion(QListWidgetItem *item)
    {
        if (!item) {
            return;
        }

        qInclusionList->addItem(item->clone());
        delete item;

        // std::vector<std::wstring> includedWindowsList{};

        // int itemCount = inclusionList->count(); // Get the total number of items
        // for (int i = 0; i < itemCount; ++i)
        // {
        //     // Get the item at the current index
        //     QListWidgetItem *currentItem = inclusionList->item(i);

        //     // Get the text from the item and add it to our list
        //     includedWindowsList.push_back(currentItem->text().toStdWString());
        // }
    }

    void MainWindow::populateLists()
    {
        // add defaults
        keybindManager.createKeybind(VK_XBUTTON1, VK_LSHIFT);
        keybindManager.createKeybind(VK_XBUTTON2, VK_LCONTROL);

        //QListWidgetItem *ffxivItem = new QListWidgetItem("FINAL FANTASY XIV");
        //addInclusion(ffxivItem);
    }

    void MainWindow::updateLists()
    {
        std::vector<std::wstring> knownWindowsList {};

        int itemCount = qInclusionList->count(); // Get the total number of items
        for (int i = 0; i < itemCount; ++i)
        {
            // Get the item at the current index
            QListWidgetItem *currentItem = qInclusionList->item(i);
            // Get the text from the item and add it to our list
            knownWindowsList.push_back(currentItem->text().toStdWString());
        }

        itemCount = qKnownWindowList->count(); // Get the total number of items
        for (int i = 0; i < itemCount; ++i)
        {
            // Get the item at the current index
            QListWidgetItem *currentItem = qKnownWindowList->item(i);
            // Get the text from the item and add it to our list
            knownWindowsList.push_back(currentItem->text().toStdWString());
        }

        std::vector<std::wstring> openWindowsList = WindowsHelpers::getAllProcessExeNames();

        std::unordered_set<std::wstring> knownSet(knownWindowsList.begin(), knownWindowsList.end());

        openWindowsList.erase( std::remove_if( openWindowsList.begin(), openWindowsList.end(), [&knownSet](const std::wstring &window) { return knownSet.contains(window); }), openWindowsList.end());

        for (const std::wstring &windowTitle : openWindowsList)
        {
            qKnownWindowList->addItem(QString::fromStdWString(windowTitle));
        }
    }

    void MainWindow::updateManagers()
    {
        focusManager.update();
        keybindManager.update();
    }

    void MainWindow::qAddInclustionButton()
    {
        QListWidgetItem *item = qKnownWindowList->currentItem();
        if(!item) return;

        qInclusionList->addItem(item->clone());
        delete item;
    }

    void MainWindow::qRemoveInclustionButton()
    {
        QListWidgetItem *item = qInclusionList->currentItem();
        if(!item) return;

        qKnownWindowList->addItem(item->clone());
        delete item;

    }

} // namespace XivInputStandalone
