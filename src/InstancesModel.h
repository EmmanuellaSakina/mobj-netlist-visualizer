#pragma once 
#include <QAbstractTableModel>
#include "Cell.h"

namespace Netlist{
    class InstancesModel : public QAbstractTableModel {
        Q_OBJECT ;
        public :
            InstancesModel ( QObject * parent = NULL );
            ~ InstancesModel ();
            void setCell ( Cell * );
            Cell * getModel ( int row );
           inline Cell* getCell();
            int rowCount (const QModelIndex & parent = QModelIndex ()) const;
            int columnCount (const QModelIndex & parent = QModelIndex ()) const;
            QVariant data (const QModelIndex & index , int role = Qt::DisplayRole) const;
            QVariant headerData ( int section, Qt :: Orientation orientation, int role = Qt :: DisplayRole ) const ;
        
        private :
            Cell * cell_ ;
    };
    inline Cell* InstancesModel::getCell(){return cell_;}
}