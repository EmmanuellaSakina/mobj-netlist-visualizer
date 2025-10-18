#ifndef NETLIST_CELL_VIEWER_H
#define NETLIST_CELL_VIEWER_H

#include <QMainWindow>
#include <QWidget>
#include "CellWidget.h"
#include "Box.h"
#include "SaveCellDialog.h"


namespace Netlist {

    class Cell;
    class NodeTerm;
    class CellsLib;
    class InstancesWidget;

    class CellViewer : public QMainWindow {
        Q_OBJECT;
    public:
                        CellViewer          ( QWidget* parent=NULL );
        virtual         ~CellViewer          ();
                Cell*    getCell             () const;
        inline  CellsLib* getCellsLib         ();  // TME9+.
    
    public slots:
                void      setCell             ( Cell* );
                void      saveCell            ();
                void      openCell            ();
                void      showCellsLib        ();  // TME9+.
                void      showInstancesWidget ();  // TME9+.

    signals:
            void cellLoaded();
    private:
        CellWidget*      cellWidget_;
        CellsLib*        cellsLib_;         // TME9+.
        InstancesWidget* instancesWidget_;  // TME9+.
        SaveCellDialog*  saveCellDialog_;
    };
    inline  CellsLib* CellViewer::getCellsLib (){ return cellsLib_;}

}

#endif