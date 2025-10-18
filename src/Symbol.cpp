#include "Symbol.h"
#include  <libxml/xmlreader.h>
#include  "Box.h"
#include  "Cell.h"
#include  "Term.h"
#include  "Shape.h"

namespace Netlist{

    using namespace std;

    Symbol :: Symbol (Cell* owner)
            :owner_(owner)
            ,shapes_()
    {}

    Symbol :: ~Symbol ()
    {}

    Cell* Symbol::getCell() const{
        return owner_;
    }

    Box Symbol::getBoundingBox  () const{
        Box bb ;
        for(vector<Shape*>::const_iterator ishap=shapes_.begin() ; ishap != shapes_.end() ; ++ishap ){
            bb.merge((*ishap)->getBoundingBox());
        }
        return bb;
    }

    Point Symbol::getTermPosition ( Term* term) const{
        return term->getPosition();
    }

    TermShape* Symbol::getTermShape    ( Term* term) const{
        TermShape* termShape;
        for (size_t i =0; i < shapes_.size(); i++){
            termShape= static_cast <TermShape*> (shapes_[i]);
            if (not termShape){
                continue;
            }
            if (termShape->getTerm()!=term){
                continue;
            }
            return termShape;
        }
        return NULL;
    }

    void Symbol::add( Shape* shape ){
        shapes_.push_back (shape);
    }

    void Symbol::remove( Shape*shape ){
        for ( vector<Shape*>::iterator ishap=shapes_.begin() ; ishap != shapes_.end() ; ++ishap ) {
            if (*ishap == shape) shapes_.erase( ishap );
        }
    }

     void Symbol::toXml ( std::ostream& stream) const{
        stream << indent++ << "<symbol>\n";
        for(size_t i=0;i<shapes_.size();++i){
           
           if(shapes_[i]!=nullptr){
                shapes_[i]->toXml(stream);
           }
        }
        stream << --indent << "</symbol>\n";
     }

    Symbol* Symbol::fromXml ( Cell* cell, xmlTextReaderPtr reader ){
        
        Symbol* symbol=NULL;
        
       
        const xmlChar* symbolTag     = xmlTextReaderConstString( reader, (const xmlChar*)"symbol" );
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

        if( (nodeName == symbolTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
             if(cell != NULL){
                symbol = cell -> getSymbol();
            }else{
                return NULL;
            }
        }



        while(true){
            int status = xmlTextReaderRead(reader);
            if (status != 1) {
                if (status != 0) {
                    std::cerr << "[ERROR] Symbol::fromXml(): Unexpected termination of the XML parser." << std::endl;
                }
            break;
            }
            switch ( xmlTextReaderNodeType(reader) ) {
                case XML_READER_TYPE_COMMENT:
                case XML_READER_TYPE_WHITESPACE:
                case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
                continue;
            }
            const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

            
            if( (nodeName == symbolTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT) ) {
                
                break;       
            }
            if(!(Shape::fromXml(symbol,reader))){
                break;
            }
        }
    
        return symbol;
    }

Symbol&  Symbol::operator=       ( const Symbol& other){
    for ( vector<Shape*>::iterator ishap=shapes_.begin() ; ishap != shapes_.end() ; ++ishap ) {
            shapes_.erase(ishap);
    }
  

    owner_= other. getCell() ;
    const std::vector<Shape*> shape = other.getShapes();


    for ( vector<Shape*>::const_iterator ishap=shape.begin() ; ishap != shape.end() ; ++ishap ) {
        if((*ishap)){
            if(dynamic_cast<LineShape*>(*ishap)){
                LineShape* lineshape = dynamic_cast<LineShape*>(*ishap);
                shapes_.push_back (lineshape);
            }
            if(dynamic_cast<ArcShape*>(*ishap)){
                ArcShape* arcShape = dynamic_cast<ArcShape*>(*ishap);
                shapes_.push_back (arcShape);
            }
            if(dynamic_cast<EllipseShape*>(*ishap)){
                EllipseShape* ellipseShape = dynamic_cast<EllipseShape*>(*ishap);
                shapes_.push_back (ellipseShape);
            }
            if(dynamic_cast<BoxShape*>(*ishap)){
                BoxShape* boxShape = dynamic_cast<BoxShape*>(*ishap);
                shapes_.push_back (boxShape);
            }
            if(dynamic_cast<TermShape*>(*ishap)){
                TermShape* termShape = dynamic_cast<TermShape*>(*ishap);
                shapes_.push_back (termShape);
            }
        }
    }

    return *this;
}
     
}