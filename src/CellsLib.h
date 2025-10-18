#ifndef NETLIST_CELLS_LIB_H
#define NETLIST_CELLS_LIB_H

//#pragma once
#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QMainWindow>
#include "CellsModel.h"





namespace Netlist{
   
    class CellViewer;
    
    class CellsLib : public QWidget {
        Q_OBJECT;
    public:
                        CellsLib       ( QWidget* parent=NULL );
            void        setCellViewer  ( CellViewer* );
            int         getSelectedRow () const;
        inline CellsModel* getBaseModel   ();
    
    public slots:
            void        load           ();
    private:
        CellViewer*  cellViewer_;
        CellsModel*  baseModel_;
        QTableView*  view_;
        QPushButton* load_;
    };

    inline CellsModel* CellsLib:: getBaseModel () {return baseModel_;}
}

#endif // NETLIST_CELLS_LIB_H
