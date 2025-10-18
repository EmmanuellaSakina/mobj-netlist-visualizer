

#include <QMainWindow>
#include <QApplication>
#include <QtGui>
#include "CellViewer.h"
#include "Cell.h"

using namespace std;
using namespace Netlist;


int main ( int argc , char * argv []) {
    
    QApplication* qa = new QApplication ( argc , argv );
    CellViewer* viewer = new CellViewer ();
  
   
     
    viewer -> show ();
    int rvalue = qa -> exec ();
    delete qa ;
    return rvalue ;
}