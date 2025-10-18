#include "CellsModel.h"
#include <QModelIndex>


namespace Netlist {
    CellsModel :: CellsModel ( QObject * parent )
                        : QAbstractTableModel ( parent )
                        
    { }
        
    CellsModel ::~ CellsModel ()
    { }

    int CellsModel::rowCount ( const QModelIndex & parent ) const{ 
        return ((Cell :: getAllCells()).size());
    }
    
    int CellsModel::columnCount ( const QModelIndex & parent ) const{ 
        return 1; 
    }

    Cell * CellsModel::getModel ( int row ){
        return Cell:: getAllCells ()[row];
    }

    QVariant CellsModel::data ( const QModelIndex & index, int role ) const{
        if ( not index.isValid ()) return QVariant ();
        
        if ( role == Qt::DisplayRole ) {
            int row = index.row ();
            return Cell::getAllCells()[row] -> getName().c_str ();
        }
        return QVariant ();
    }

    QVariant CellsModel::headerData ( int section, Qt :: Orientation orientation, int role ) const{
        if ( orientation == Qt :: Vertical ) return QVariant ();
        if ( role != Qt :: DisplayRole ) return QVariant ();
        switch ( section ) {
            case 0: return " Cell " ;
        }
        return QVariant ();
    }

    void  CellsModel::updateDatas (){
        
        emit layoutAboutToBeChanged();
        emit layoutChanged();
    }

}