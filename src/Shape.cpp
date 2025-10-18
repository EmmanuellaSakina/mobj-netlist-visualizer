#include  <libxml/xmlreader.h>
#include "Shape.h"
#include "Box.h"
#include "Point.h"
#include "Cell.h"
#include "Symbol.h"
#include "Indentation.h"
#include "XmlUtil.h"
#include "Term.h"




namespace Netlist{

    using namespace std;
    
    /*Fonctions pour Shape*/
    
    Shape :: Shape ( Symbol * owner ) 
          : owner_ ( owner )
    { owner_-> add ( this ); }

    Shape ::~ Shape ()
    { owner_ -> remove ( this ); }

     
    Shape* Shape::fromXml ( Symbol* owner, xmlTextReaderPtr reader ){
        // Factory-like method.
        const xmlChar* boxTag
            = xmlTextReaderConstString( reader, (const xmlChar*)"box" );
        const xmlChar* ellipseTag
            = xmlTextReaderConstString( reader, (const xmlChar*)"ellipse" );
        const xmlChar* arcTag
            = xmlTextReaderConstString( reader, (const xmlChar*)"arc" );
        const xmlChar* lineTag
            = xmlTextReaderConstString( reader, (const xmlChar*)"line" );
        const xmlChar* termTag
            = xmlTextReaderConstString( reader, (const xmlChar*)"term" );
        const xmlChar* nodeName
            = xmlTextReaderConstLocalName( reader );

        Shape* shape = NULL;
        if (boxTag == nodeName){
            shape = BoxShape::fromXml( owner, reader );
        }
        if (ellipseTag == nodeName){
            shape = EllipseShape::fromXml( owner, reader );
        }
        if (arcTag == nodeName){
            shape = ArcShape::fromXml( owner, reader );
        }
        if (lineTag == nodeName){
            shape = LineShape::fromXml( owner, reader );
        }
        if (termTag == nodeName){
            shape = TermShape::fromXml( owner, reader );
        }

        if (shape == NULL)
            cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
                << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;

        return shape;
    }

    
    /*Fonctions pour BoxShape*/
    

    BoxShape :: BoxShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 )
            : Shape (owner)
            , box_ ( x1 , y1 , x2 , y2 )
    {}

    BoxShape ::~ BoxShape ()
    { }

    Box BoxShape :: getBoundingBox () const
    { return box_ ; }
    

    void BoxShape::toXml( std::ostream& stream) const{
        stream << indent << "<box x1=\""  << box_.getX1()
                        <<    "\" y1=\""  << box_.getY1()
                        <<    "\" x2=\""  << box_.getX2()
                        <<    "\" y2=\"" << box_.getY2 () << "\"/>\n";
    }

    BoxShape* BoxShape::fromXml(Symbol* owner, xmlTextReaderPtr reader){
        const xmlChar* boxTag     = xmlTextReaderConstString( reader, (const xmlChar*)"box" );
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );
    
        BoxShape* box  = NULL;
       

        if ( (nodeName == boxTag)  and  (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ){
            
        
            std::string x1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x1" ) );
            std::string y1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y1") );
            std::string x2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x2") );
            std::string y2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y2") );
            
            box = new BoxShape (owner, stoi(x1),stoi(y1),stoi(x2),stoi(y2));
             
        }

        return box;
    }


    /*Fonctions pour LineShape*/

    LineShape :: LineShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 )
            : Shape (owner)
            , x1_ ( x1 ) 
            , y1_ ( y1 ) 
            , x2_ ( x2 ) 
            , y2_ ( y2 )
    { }

    LineShape ::~ LineShape () { }

    void LineShape::toXml( std::ostream& stream ) const{
        stream << indent << "<line x1 =\""  << x1_
                        <<    "\" y1=\""  << y1_
                        <<    "\" x2=\""  << x2_
                        <<    "\" y2=\"" << y2_ << "\"/>\n";
    }  


    LineShape* LineShape::fromXml(Symbol* owner, xmlTextReaderPtr reader){
        const xmlChar* lineTag     = xmlTextReaderConstString( reader, (const xmlChar*)"line" );
    
    
        LineShape* line  = NULL;
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

        if ( (nodeName == lineTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
            
            
            std::string x1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x1" ) );
            std::string y1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y1") );
            std::string x2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x2") );
            std::string y2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y2") );
            
            line = new LineShape (owner, stoi(x1),stoi(y1),stoi(x2),stoi(y2));
                
        }
        return line;
    }
    Box LineShape :: getBoundingBox () const
    { return Box(x1_,y1_,x2_,y2_) ; }



 /*Fonctions pour ArcShape*/

    ArcShape :: ArcShape ( Symbol *owner ,int start, int span, int x1 , int y1 , int x2 , int y2 )
            : Shape (owner)
            , box_(x1,y1,x2,y2)
            , start_ ( start ) 
            , span_ ( span ) 
            
    { }

    ArcShape ::~ ArcShape () { }

    void ArcShape::toXml( std::ostream& stream ) const{
        stream << indent << "<arc x1 =\""  << box_.getX1()
                        <<    "\" y1=\""  << box_.getY1()
                        <<    "\" x2=\""  << box_.getX2()
                        <<    "\" y2=\"" <<  box_.getY2()
                        <<    "\" start=\"" <<  start_
                        <<    "\" span=\"" <<  span_<< "\"/>\n";
    }  


    ArcShape* ArcShape::fromXml(Symbol* owner, xmlTextReaderPtr reader){
        const xmlChar* arcTag     = xmlTextReaderConstString( reader, (const xmlChar*)"arc" );
    
    
        ArcShape* arc  = NULL;
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

        if ( (nodeName == arcTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
        
            std::string x1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x1" ) );
            std::string y1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y1") );
            std::string x2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x2") );
            std::string y2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y2") );
            std::string start =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"start") );
            std::string span =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"span") );

            
            arc = new ArcShape (owner,stoi(start),stoi(span), stoi(x1),stoi(y1),stoi(x2),stoi(y2));
                
        }
        return arc;
    }
    Box ArcShape :: getBoundingBox () const
    { return Box(box_.getX1(),box_.getY1(),box_.getX2(),box_.getY2()) ; }

 /*Fonctions pour EllipseShape*/

    EllipseShape :: EllipseShape ( Symbol *owner ,int x1 , int y1 , int x2 , int y2 )
            : Shape (owner)
            , box_(x1,y1,x2,y2)
    { }

    EllipseShape ::~ EllipseShape () { }

    void EllipseShape::toXml( std::ostream& stream ) const{
        stream << indent << "<ellipse x1 =\""  << box_.getX1()
                        <<    "\" y1=\""  << box_.getY1()
                        <<    "\" x2=\""  << box_.getX2()
                        <<    "\" y2=\"" <<  box_.getY2()<< "\"/>\n";
    }  


    EllipseShape* EllipseShape::fromXml(Symbol* owner, xmlTextReaderPtr reader){
        const xmlChar* ellipseTag     = xmlTextReaderConstString( reader, (const xmlChar*)"ellipse" );
    
    
        EllipseShape* ellipse  = NULL;
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

        if ( (nodeName == ellipseTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
        
            std::string x1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x1" ) );
            std::string y1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y1") );
            std::string x2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x2") );
            std::string y2 =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y2") );

            
            ellipse = new EllipseShape (owner,stoi(x1),stoi(y1),stoi(x2),stoi(y2));
                
        }
        return ellipse;
    }
    Box EllipseShape :: getBoundingBox () const
    { return Box(box_.getX1(),box_.getY1(),box_.getX2(),box_.getY2()) ; }



    /*Fonctions de TermShape*/


    TermShape :: TermShape ( Symbol * owner , std::string name, int x1 , int y1, NameAlign align )
            : Shape (owner)
            , term_ ( nullptr) 
            , x1_ ( x1 ) 
            , y1_ ( y1 )
            ,align_(align)
    {
    Cell * cell = owner->getCell ();
    term_ = cell -> getTerm ( name );
    }

    TermShape ::~ TermShape () { }

    TermShape::NameAlign TermShape::toAlign(std::string s_align){
        if((s_align.compare("top_left")) ==0){
            return TopLeft;
        }
        if((s_align.compare("top_right")) ==0){
            return TopRight;
        }
        if((s_align.compare("bottom_left")) ==0){
            return BottomLeft;
        }
        return BottomRight;
    }

   

   
    Box TermShape :: getBoundingBox () const
    { return Box ( x1_ -3, y1_-3 , x1_+3 , y1_ +3); }


    void TermShape::toXml( std::ostream& stream ) const{
        string align;
        if(align_ == TopLeft) align = "top_left";
        if(align_ == TopRight) align = "top_right";
        if(align_ == BottomLeft) align = "bottom_left";
        if(align_ == BottomRight) align = "bottom_right";

        stream << indent << "<term name=\""  << term_->getName()
                        <<    "\" x1=\""  << x1_
                        <<    "\" y1=\""  << y1_
                        <<    "\" align=\"" << align << "\"/>\n";
    }

   
    TermShape* TermShape::fromXml(Symbol* owner, xmlTextReaderPtr reader){
        const xmlChar* termTag     = xmlTextReaderConstString( reader, (const xmlChar*)"term" );
    
    
        TermShape* term  = NULL;
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

        if ( (nodeName == termTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
           
            
            std::string termName =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name") );
            std::string x1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x1" ) );
            std::string y1 = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y1") );
            std::string align =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"align") );

            if (not termName.empty()){
                term = new TermShape (owner,termName, stoi(x1), stoi(y1), toAlign(align));
            }else{
                std::cerr << "[ERROR] Term::fromXml(): Unknown or misplaced tag <" << nodeName
                << "> (line:" << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
            }
                
        }
        return term;
    }

}