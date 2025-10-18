
#pragma once 
#include <QDialog>
#include <QLineEdit>

namespace Netlist{

    class OpenCellDialog : public QDialog {
    Q_OBJECT ;
        
        public :
            OpenCellDialog ( QWidget * parent = NULL );
            static const QString run ();
            const QString getCellName () const ;
        
        protected :
            QLineEdit * lineEdit_ ;
    };
}