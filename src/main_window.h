#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QListWidget>
#include <QLabel>
#include <QListWidgetItem>

#include "focus_manager.h"
#include "keybind_manager.h"

namespace XivInputStandalone
{
    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        explicit MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

    private slots:
    void qAddInclustionButton();
    void qRemoveInclustionButton();

    private:
        void createToolbar();
        void createUI();

        void updateManagers();
        
        void addInclusion(QListWidgetItem *item);
        void populateLists();
        void updateLists();

        QLabel *activeWindowLabel;

        QListWidget *qInclusionList;
        QListWidget *qKnownWindowList;

        QTimer inputsTimer; 
        QTimer windowsTimer; 

        FocusManager focusManager {};
        KeybindManager keybindManager {&focusManager, this};
    };
}