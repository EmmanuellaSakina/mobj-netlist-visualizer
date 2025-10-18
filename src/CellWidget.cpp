// -*- explicit-buffer-name: "CellWidget.cpp<M1-MOBJ/8-10>" -*-

#include  <QResizeEvent>
#include  <QPainter>
#include  <QPen>
#include  <QBrush>
#include  <QFont>
#include  <QList>
#include  <QStaticText>
#include  <QApplication>
#include <QKeyEvent>
#include <QPolygon>
#include <vector>
#include  "CellWidget.h"
#include  "Term.h"
#include  "Instance.h"
#include  "Symbol.h"
#include  "Shape.h"
#include  "Cell.h"
#include  "Line.h"
#include  "Node.h"
#include  "Net.h"


namespace Netlist {

    using namespace std;


    ostream& operator<< ( ostream& o, const QRect& rect )
    {
      o << "<QRect x:" << rect.x()
        <<       " y:" << rect.y()
        <<       " w:" << rect.width()
        <<       " h:" << rect.height() << ">";
      return o;
    }


    ostream& operator<< ( ostream& o, const QPoint& p )
    { o << "<QRect x:" << p.x() << " y:" << p.y() << ">"; return o; }



    CellWidget::CellWidget ( QWidget* parent )
      : QWidget(parent)
      , cell_  (NULL)
      , viewport_(0,0,500,500)
    {
      setAttribute    ( Qt::WA_OpaquePaintEvent );
      setAttribute    ( Qt::WA_NoSystemBackground );
      setAttribute    ( Qt::WA_StaticContents );
      setSizePolicy   ( QSizePolicy::Expanding, QSizePolicy::Expanding );
      setFocusPolicy  ( Qt::StrongFocus );
      setMouseTracking( true );
    }


    CellWidget::~CellWidget ()
    { }


    void  CellWidget::setCell ( Cell* cell )
    {
      cell_ = cell;
      
      repaint();
    }


    QSize  CellWidget::minimumSizeHint () const
    { return QSize(500,500); }


    void  CellWidget::resizeEvent ( QResizeEvent* event )
    { repaint(); }


    void  CellWidget::paintEvent ( QPaintEvent* event )
    {
      
      QFont  textFont = QFont( "Arial", 8);

      

      QPainter painter(this);
      painter.setFont      ( textFont );
      painter.setBackground( QBrush( Qt::black ) );
      painter.eraseRect    ( QRect( QPoint(0,0), size() ) );


      painter.setPen( QPen( Qt::white ) );


      query(15,painter);
    }

    void CellWidget::keyPressEvent  ( QKeyEvent* event ){
      event->ignore();
      if(event->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier)) return;

      switch(event->key()){
        case Qt:: Key_Up : goUp(); break;
        case Qt:: Key_Down : goDown(); break;
        case Qt:: Key_Left : goLeft(); break;
        case Qt:: Key_Right : goRight(); break;
      }
      event->accept();
    }

    
    
  void CellWidget::query ( unsigned int flags , QPainter& painter ) {

    
    
   QString cellName = "NULL";
    
   if((not(cell_)) or (not flags)) {
      if (cell_) cellName = cell_->getName().c_str();
      int frameWidth  = 460;
      int frameHeight = 100;
      QRect nameRect ( (size().width ()-frameWidth )/2
                    , (size().height()-frameHeight)/2
                    , frameWidth
                    , frameHeight
                    );
      QFont  textFont = QFont( "URW Bookman L", 36);
      painter.setFont      ( textFont );
      painter.drawRect( nameRect );
      painter.drawText( nameRect, Qt::AlignCenter, cellName );

      return ;
    }
    
    const vector <Instance*>&instances = cell_-> getInstances ();
    
    for ( size_t i=0 ; i < instances.size () ; ++i ) {
     
      Point instPos = instances [i] -> getPosition ();
      QPoint instPosScreen = pointToscreenPoint(instPos);
      QString instName = QString(instances [i] -> getName ().c_str());
      const Symbol* symbol = instances [i] -> getMasterCell () -> getSymbol ();
      
      if (not symbol) continue ;
      
      if (flags & InstanceShapes) {
        const vector <Shape*>&shapes = symbol -> getShapes ();
        
        for ( size_t j = 0 ; j < shapes.size() ; ++ j) {
          
          painter.setPen( QPen( Qt::darkGreen ) );
          
          BoxShape * boxShape = dynamic_cast <BoxShape*>(shapes [j]);
          
          if ( boxShape ) {
            Box box = boxShape -> getBoundingBox ();
            QRect rect = boxToScreenRect ( box.translate(instPos));
            painter.drawRect ( rect );
          }
         
         TermShape* termShape=  dynamic_cast <TermShape*>(shapes [j]);
          
          if (termShape) {
            if( flags & TermInstance){
           
              Box box = termShape -> getBoundingBox ();
              TermShape::NameAlign align = termShape->getAlign();
              QString termName = QString(termShape->getTerm()->getName().c_str());
              QRect rect = boxToScreenRect (box.translate(instPos));
              painter.setPen( QPen( Qt::darkCyan ) );
              painter.fillRect (rect,Qt::darkCyan );
              painter.drawRect ( rect);
              
              QRect textRect ;
              if(align == 2){ //TopRight
                textRect = rect.translated(-(rect.right()-rect.left()),(rect.top()-rect.bottom()));
                 painter.drawText(textRect.right()+2,textRect.top()+2,termName);
              }
              
              if(align == 1){ //TopLeft
                textRect = rect.translated((rect.right()-rect.left()),(rect.top()-rect.bottom()));
                 painter.drawText(textRect.right()+2,textRect.top()+2,termName);
              }
              
              if(align == 4){ //BottomRight
                textRect = rect.translated((rect.right()-rect.left()),-(rect.top()-rect.bottom()));
                 painter.drawText(textRect.right()-2,textRect.bottom()+2,termName);
              }
              
              if(align == 3){ //BottomLeft
                textRect = rect.translated(-(rect.right()-rect.left()),-(rect.top()-rect.bottom()));
                painter.drawText(textRect.right()-2,textRect.bottom()+2,termName);
              }
              
            }
          }

          EllipseShape* ellipseShape=  dynamic_cast <EllipseShape*>(shapes [j]);
          
          if (ellipseShape) {
            Box box = ellipseShape -> getBoundingBox ();
            QRect rect = boxToScreenRect (box.translate(instPos));
            painter.drawEllipse ( rect );
          }

          ArcShape* arcShape=  dynamic_cast <ArcShape*>(shapes [j]);
          
          if (arcShape) {
            Box box = arcShape -> getBoundingBox ();
            QRect rect = boxToScreenRect ( box.translate(instPos));
            painter.drawArc (rect,arcShape-> getStartAngle()*16, arcShape-> getSpanAngle()*16);
          }

          LineShape* lineShape=  dynamic_cast <LineShape*>(shapes [j]);
          
          if (lineShape) {
            Box box = lineShape -> getBoundingBox ();
            QRect rect = boxToScreenRect ( box.translate(instPos));
            QPoint botR = rect.bottomRight();
            QPoint botL = rect.topLeft();
            painter.drawLine (botR.x(),botR.y(),botL.x(),botL.y());
          }
          painter.drawText(instPosScreen.x(),instPosScreen.y()+20,instName);
        }
      }
    
    }

    /*AFFICHAGE DES TERMS DES SHAPES */
      
    const vector <Term*>&terms = cell_-> getTerms ();
    if(flags & TermModel ){
      for ( size_t i=0 ; i < terms.size () ; ++i ) {
          
        QString termName = QString ( terms[i]->getName().c_str());
        QPoint termPos = pointToscreenPoint(terms[i]->getPosition());
        Term::Direction termDir = terms[i]->getDirection();
        painter.setPen( QPen( Qt::green ) );
          
        painter.setBrush(QBrush (Qt:: green));
          
        if (termDir == 1){ //in
          
          QPoint points[5] = {
          termPos,
          QPoint(termPos.x() -10,termPos.y()-5),
          QPoint(termPos.x()-15,termPos.y()-5),
          QPoint(termPos.x()-15,termPos.y()+5),
          QPoint(termPos.x()-10,termPos.y()+5),
          };
          painter.drawPolygon(points , 5);
          painter.drawText(termPos.x()-20,termPos.y()+15,termName);
        }
          
        if  (termDir == 2){ //out
          QPoint points[5] = {
          termPos,
          QPoint(termPos.x() +10,termPos.y()-5),
          QPoint(termPos.x()+15,termPos.y()-5),
          QPoint(termPos.x()+15,termPos.y()+5),
          QPoint(termPos.x()+10,termPos.y()+5),
          };
          painter.drawPolygon(points , 5);
          painter.drawText(termPos.x()+20,termPos.y()+15,termName);
        }
      }
    }
    
    /*AFFICHAGE DES LIGNES */
    const vector <Net*>&nets = cell_-> getNets ();
    if(flags & LineModel){
      for ( size_t i=0 ; i < nets.size () ; ++i ) {
        
        const vector <Line*>&lines = nets[i]-> getLines ();

        for ( size_t j=0 ; j < lines.size () ; ++j ) {


          NodeTerm* sourceTerm = dynamic_cast <NodeTerm*> (lines[j]->getSource());
          NodeTerm* targetTerm = dynamic_cast <NodeTerm*> (lines[j]->getTarget());
          Point instPosS ;
          Point instPosT ;
          QPoint posSource = pointToscreenPoint (lines[j]->getSourcePosition());
          QPoint posTarget = pointToscreenPoint (lines[j]->getTargetPosition());
         
          if(sourceTerm){ //c'est un noeud de term
            Term* termSource = sourceTerm->getTerm();
            if(termSource -> isInternal()){  // c'est un term d'instance
              instPosS = termSource->getInstance() -> getPosition();
              Symbol* symbol = termSource->getInstance() -> getMasterCell() -> getSymbol();
              const vector <Shape*>&shapes = symbol -> getShapes ();
        
              for ( size_t k = 0 ; k < shapes.size() ; ++ k) {

                TermShape* termShape = dynamic_cast <TermShape*>(shapes [k]);

                if(termShape){
                  if(termShape->getTerm()->getName() == termSource->getName()){
                    posSource =pointToscreenPoint ((Point(termShape->getX(),termShape->getY())).translate(instPosS));
                    break;
                  }
                }
              }
            }
          }

          if(targetTerm){ //c'est un noeud de term
            Term* termTarget = targetTerm->getTerm();
            if(termTarget -> isInternal()){  // c'est un term d'instance
              instPosT = termTarget->getInstance() -> getPosition();
              Symbol* symbol = termTarget->getInstance() -> getMasterCell() -> getSymbol();
              const vector <Shape*>&shapes = symbol -> getShapes ();
        
              for ( size_t j = 0 ; j < shapes.size() ; ++ j) {

                TermShape* termShape = dynamic_cast <TermShape*>(shapes [j]);

                if(termShape){
                  if(termShape->getTerm()->getName() == termTarget->getName()){
                    posTarget =pointToscreenPoint ((Point(termShape->getX(),termShape->getY())).translate(instPosT));
                    break;
                  }
                }
              }
           }
          }
          painter.setPen( QPen( Qt::darkYellow ) );
          painter.drawLine(posSource,posTarget);
        
        }
         /*AFFICHAGES DES NOEUDS INTERNES LIÉES À PLUSIEURS LIGNES */  
        const vector <Node*>&nodes = nets[i]-> getNodes ();
      
        for ( size_t j=0 ; j < nodes.size () ; ++j ) {
         NodePoint* nodePoint = dynamic_cast <NodePoint*> (nodes[j]);
          if(nodePoint){
            const vector <Line*>&lines = nodePoint-> getLines ();
            if(lines.size()>2){
              painter.setPen( QPen( Qt::yellow ) );
              painter.drawEllipse (pointToscreenPoint(nodes[j]-> getPosition()),3,3);    
            }
          }
        }
      }
    }
  }
  
}  // Netlist namespace.
