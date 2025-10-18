#ifndef NETLIST_SHAPE_H
#define NETLIST_SHAPE_H

#include  <libxml/xmlreader.h>
#include  <string>
#include  <vector>
#include <iostream>
#pragma once
#include "Box.h"
#include "Cell.h"
#include "Term.h"
#include "Symbol.h"


namespace Netlist{
    
    class Shape  {
        public :
                Shape ( Symbol * );
                virtual ~ Shape ();
                inline Symbol * getSymbol () const ;
                virtual Box getBoundingBox () const = 0;
                static Shape* fromXml ( Symbol* , xmlTextReaderPtr );
                virtual void  toXml   ( std::ostream& ) const= 0;
        private :
                Symbol * owner_ ;
    };

    inline Symbol * Shape :: getSymbol () const { return owner_ ; }
    
    class BoxShape : public Shape {
        public :
                BoxShape ( Symbol * ,  int x1 , int y1 , int x2 , int y2);
                virtual ~ BoxShape ();
                virtual Box getBoundingBox () const ;
                static  BoxShape* fromXml(Symbol*, xmlTextReaderPtr);
                void toXml( std::ostream& ) const;
        private :
                Box box_ ;
    };


    class LineShape : public Shape{
        public :
                LineShape ( Symbol * ,int x1 , int y1 , int x2 , int y2 );
                virtual ~ LineShape ();
                virtual Box getBoundingBox () const ;
                static  LineShape* fromXml(Symbol*, xmlTextReaderPtr);
                void toXml( std::ostream& ) const;
        private :
                int x1_ , y1_ , x2_ , y2_ ;
    };

    class ArcShape : public Shape{
        public :
                ArcShape ( Symbol * ,int start, int span, int x1 , int y1 , int x2 , int y2 );
                virtual ~ ArcShape ();
                virtual Box getBoundingBox () const ;
                inline int getStartAngle() const;
                inline int getSpanAngle() const;
                static  ArcShape* fromXml(Symbol*, xmlTextReaderPtr);
                void toXml( std::ostream& ) const;
        private :
                Box box_ ;
                int start_ , span_;
    };
    inline int ArcShape::getStartAngle() const{ return start_;}
    inline int ArcShape::getSpanAngle() const {return span_;}

    class EllipseShape : public Shape{
        public :
                EllipseShape ( Symbol * , int x1 , int y1 , int x2 , int y2 );
                virtual ~ EllipseShape ();
                virtual Box getBoundingBox () const ;
                static  EllipseShape* fromXml(Symbol*, xmlTextReaderPtr);
                void toXml( std::ostream& ) const;
        private :
                Box box_ ;
               
    };



    class TermShape : public Shape{
        public:
                enum NameAlign { TopLeft=1, TopRight=2, BottomLeft=3, BottomRight=4 };
        public :
                TermShape ( Symbol * , std::string name , int x1 , int y1, NameAlign align);
                virtual ~ TermShape ();
                virtual Box getBoundingBox () const ;
                inline Term * getTerm () const ;
                inline int getX () const ;
                inline int getY () const ;
                inline NameAlign getAlign () const;
                void toXml( std::ostream& ) const;
                static  TermShape* fromXml(Symbol*, xmlTextReaderPtr);
                static  NameAlign toAlign(std::string );
                
        private :
                Term * term_ ;
                int x1_ , y1_ ;
                NameAlign align_;
    };


inline Term * TermShape::getTerm () const  { return term_;}
inline int TermShape::getX () const { return x1_;}
inline int TermShape::getY () const { return y1_;}
inline TermShape::NameAlign TermShape::getAlign () const { return align_;}

}
#endif  // NETLIST_SHAPE_H