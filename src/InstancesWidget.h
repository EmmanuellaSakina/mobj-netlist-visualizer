
#pragma once 
#include <QWidget>
#include <QMainWindow>
#include <QTableView>
#include <QPushButton>
#include "InstancesModel.h"



namespace Netlist{
    class CellViewer;
    class InstancesWidget : public QWidget {
        Q_OBJECT;
    public:
                    InstancesWidget ( QWidget* parent=NULL );
                void  setCellViewer   ( CellViewer* );
                int   getSelectedRow  () const;
        inline  void  setCell         ( Cell* );
        inline  InstancesModel* getInstancesModel();
    public slots:
                void  load            ();
    private:
                CellViewer*     cellViewer_;
                InstancesModel* baseModel_;
                QTableView*     view_;
                QPushButton*    load_;
    };

    inline void InstancesWidget::setCell (Cell* cell){ baseModel_->setCell(cell);}
    inline  InstancesModel* InstancesWidget::getInstancesModel() { return baseModel_;}

}