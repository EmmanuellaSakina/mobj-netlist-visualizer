// -*- explicit-buffer-name: "CellWidget.h<M1-MOBJ/8-10>" -*-

#ifndef NETLIST_CELL_WIDGET_H
#define NETLIST_CELL_WIDGET_H

//#pragma once 
#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QRect>
#include <QPoint>
class QPainter;
#include "Box.h"
#include "Point.h"


namespace Netlist {

  class Cell;
  class NodeTerm;


  class CellWidget : public QWidget {
      Q_OBJECT;
    public:
      static const int InstanceShapes = (1 << 0);
      static const int TermInstance = (1 << 1);
      static const int TermModel = (1 << 2);
      static const int LineModel = (1 << 3);

    public:
                      CellWidget         ( QWidget* parent=NULL );
      virtual        ~CellWidget         ();
              void    setCell            ( Cell* );
      inline  Cell*   getCell            () const;
      inline  int     xToScreenX (int x) const;
      inline  int     yToScreenY (int y) const;
      inline  int     screenXToX (int x) const;
      inline  int     screenYToY (int y) const;
      inline  QRect   boxToScreenRect(const Box&) const;
      inline  QPoint  pointToscreenPoint (const Point&) const;
      inline  Box     screenRectToBox (const QRect ) const;
      inline  Point   screenPointToPoint(const QPoint) const;
      inline  void    goRight ();
      inline  void    goLeft  ();
      inline  void    goDown  ();
      inline  void    goUp    ();
      virtual QSize   minimumSizeHint    () const;
      virtual void    resizeEvent        ( QResizeEvent* );
      void            query              ( unsigned int flags , QPainter& painter );

    protected slots:
      virtual void    paintEvent         ( QPaintEvent* );
      virtual void keyPressEvent         ( QKeyEvent* );
   
    private:
      Cell* cell_;
      Box viewport_;
  };


  inline  Cell* CellWidget::getCell () const { return cell_; }

  inline  int   CellWidget:: xToScreenX( int x) const { return (x-viewport_.getX1());}
  inline  int   CellWidget:: yToScreenY (int y) const{ return (viewport_.getY2()-y); }
  inline  int   CellWidget:: screenXToX (int x) const{ return (x+viewport_.getX1()); }
  inline  int   CellWidget:: screenYToY (int y) const{ return (viewport_.getY2()-y); }
  
  inline  QPoint  CellWidget:: pointToscreenPoint (const Point& point) const { int xscreen = xToScreenX (point.getX()); 
                                                                               int yscreen = yToScreenY (point.getY()); 
                                                                               return QPoint(xscreen,yscreen);}
  inline  QRect   CellWidget:: boxToScreenRect    (const Box& box ) const { const QPoint& pTopLeft = pointToscreenPoint (Point(box.getX2(),box.getY2())) ; 
                                                                            const QPoint& pBotRight = pointToscreenPoint (Point(box.getX1(),box.getY1())); 
                                                                            return QRect(pTopLeft,pBotRight);}
  inline  Point   CellWidget:: screenPointToPoint(const QPoint qpoint) const { int x = screenXToX (qpoint.x()); 
                                                                               int y = screenYToY (qpoint.y()); 
                                                                               return Point(x,y);}
  inline  Box     CellWidget:: screenRectToBox (const QRect qrect ) const  { QPoint pTopLeft = qrect.topLeft(); 
                                                                             QPoint pBotRight = qrect.bottomRight() ; 
                                                                             int x1 = screenXToX (pBotRight.x());
                                                                             int y1 = screenYToY (pBotRight.y());
                                                                             int x2 = screenXToX (pTopLeft.x());
                                                                             int y2 = screenYToY (pTopLeft.y());
                                                                             return Box (x1,y1,x2,y2);}
  inline  void    CellWidget:: goRight () {viewport_.translate(20,0); repaint();}
  inline  void    CellWidget:: goLeft  () {viewport_.translate(-20,0); repaint();}
  inline  void    CellWidget:: goUp    () {viewport_.translate(0,20); repaint();}
  inline  void    CellWidget:: goDown  () {viewport_.translate(0,-20); repaint();}

  


}  // Netlist namespace.

#endif  // NETLIST_CELL_WIDGET_H
