#include <QMenu>
#include <QMenuBar>
#include <QTableView>
#include "CellViewer.h"
#include "Cell.h"
#include "OpenCellDialog.h"
#include "InstancesWidget.h"
#include "CellsLib.h"
#include "Error.h"



namespace Netlist{

    CellViewer::CellViewer  (QWidget* parent)
                : QMainWindow ( parent )
                , cellWidget_ ( NULL )
                , cellsLib_ (new CellsLib(parent))
                , instancesWidget_(new InstancesWidget(parent))
                , saveCellDialog_ ( NULL )
                
    {
        cellWidget_ = new CellWidget ();
        saveCellDialog_ = new SaveCellDialog ( this );
        setCentralWidget ( cellWidget_ );
        cellsLib_->setCellViewer(this);
        instancesWidget_->setCellViewer(this);

        
        QMenu* fileMenu = menuBar () -> addMenu ( "&File");
        QAction* action = new QAction ( "&Save As" , this );
        action -> setStatusTip ( "Save to disk (rename) the Cell" );
        action -> setShortcut ( QKeySequence ( "CTRL+S") );
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL ( triggered ()) , this , SLOT ( saveCell ()) );
        
        action = new QAction ( "&Quit" , this );
        action -> setStatusTip ( "Exit the Netlist Viewer" );
        action -> setShortcut ( QKeySequence ( "CTRL+Q" ) );
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL ( triggered ()) , this , SLOT ( close ()) );
        
        action = new QAction ( "&Open" , this );
        action -> setStatusTip ( "Open Cell" );
        action -> setShortcut ( QKeySequence ( "CTRL+O" ) );
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL ( triggered ()) , this , SLOT ( openCell ()) );

        action = new QAction ( "&Instances Table" , this );
        action -> setStatusTip ( "Open Instances Table" );
        action -> setShortcut ( QKeySequence ( "CTRL+I" ) );
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL ( triggered ()) , this , SLOT ( showInstancesWidget ()) );

        action = new QAction ( "&Cell Table" , this );
        action -> setStatusTip ( "Open Cell Table" );
        action -> setShortcut ( QKeySequence ( "CTRL+C" ) );
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL ( triggered ()) , this , SLOT ( showCellsLib ()) );

                
    }

    CellViewer:: ~CellViewer ()
    {}

    void CellViewer :: saveCell (){
        Cell* cell = getCell ();
        if ( cell == NULL ) return ;
        
        QString cellName = cell -> getName().c_str();
        if ( saveCellDialog_ -> run (cellName )) {
            cell -> setName ( cellName.toStdString () );
            cell -> save ( cellName.toStdString () );
        }
    }

    Cell* CellViewer ::getCell() const{
        return cellWidget_ -> getCell();
    }

    void CellViewer ::setCell ( Cell* cell ){
        cellWidget_ -> setCell(cell );
        instancesWidget_->setCell(cell );
       
    }


    void   CellViewer::openCell (){
        QString cellName = OpenCellDialog::run ();
        
        if ( not(cellName.isEmpty()) ) {
          Cell* cell = Cell::find(cellName.toStdString ());
            if(not (cell)){
                try {
                cell = Cell::load (cellName.toStdString () ); 
                }
                catch (Error &e){
                    std::cerr << " [ ERROR ] ␣ " << e . what () << std::endl ;
                    exit (1);
                }
            }
            emit cellLoaded(); 
            setCell(cell);
        }  
        
    }

    void CellViewer::showCellsLib(){
        cellsLib_->show();

    }

    void  CellViewer::showInstancesWidget (){
        instancesWidget_->show();
    }
}














