#include  <libxml/xmlreader.h>
#include "XmlUtil.h"

#include <iostream>
#include <string>
#include <vector>
#include "Term.h"
#include "Node.h"
#include "Net.h"
#include "Instance.h"
#include "Cell.h"



namespace Netlist{
    
    Term :: Term( Cell* owner, const std::string& name, Direction direction )
            :owner_ (owner)
            ,name_(name)
            ,direction_(direction)
            ,type_(External)
            ,net_ (NULL)
            ,node_(this)
    { owner->add(this); }

    Term :: Term( Instance* owner , const Term* modelTerm )
            :owner_ (owner)
            ,name_(modelTerm->name_)
            ,direction_(modelTerm->direction_)
            ,type_(Internal)
            ,net_(NULL)
            ,node_(this)
    { owner->add(this); }

    Term :: ~Term ()
    {
    if (net_!=NULL){
        net_->remove(&node_);
    }
    if (type_== Internal){
        static_cast<Instance*>(owner_)->remove(this);
    }
    if (type_== External){
        static_cast<Cell*>(owner_)->remove(this);
    }

    }

    
    Cell* Term::getOwnerCell () const{
        return ((type_== External)? static_cast<Cell*>(owner_):NULL);
    }
    

    std::string Term::toString    ( Type t){
        if(t == Internal){
            return "Internal";
        }else{
            return "External";
        }
    }
    std::string Term::toString    ( Direction d){
        if(d == In){
            return "In";
        }
        if(d == Out){
            return "Out";
        }
        if(d == Inout){
            return "Inout";
        }
        if (d == Tristate){
            return "Tristate";
        }
        if (d == Transcv){
            return "Transcv";
        }else{
            return "Unknown";
        }
    }
    Term::Direction Term::toDirection ( std::string s_direction ){
        if (s_direction[0] == 'I'){
            if(s_direction[2] == 'o'){
                return Inout;
            }else{
                return In;
            }
        }
        if (s_direction[0] == 'T'){
            if(s_direction[2] == 'i'){
                return Tristate;
            }else{
                return Transcv;
            }
        }
        if(s_direction[0] == 'O'){
            return Out;
        }else{
            return Unknown;
        }
    }
    Term::Type Term::toType ( std::string s_type ){
        if((s_type.compare("Internal")) ==0){
            return Internal;
        }
        return External;
        
    }
    
    void Term::setNet ( Net*net ){
        if(net==NULL){
            net_->remove(&node_);
            net_=NULL;
            return;
        }
        net_=net;
        net_->add(&node_);
    }
    void Term::setNet ( const std::string& name ){
        setNet(getOwnerCell()->getNet(name));
        
    }
    void Term::setPosition  ( const Point& point ){
        node_.setPosition(point);
    }
    void Term::setPosition  ( int x, int y ){
        node_.setPosition(x,y);
    }
    void  Term::toXml ( std::ostream& stream )
    {
        Point point = getPosition();
        stream << indent << "<term name=\"" << name_ <<"\""<<" direction=\"" <<toString(direction_)<< "\""<<" x=\"" << point.getX()<<"\""<<" y=\"" << point.getY()<< "\"/>\n";
    }

    Term* Term::fromXml(Cell* cell, xmlTextReaderPtr reader)
{
  const xmlChar* termTag     = xmlTextReaderConstString( reader, (const xmlChar*)"term" );
  
  
    Term* term   = NULL;
    const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

    if ( (nodeName == termTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
       
        std::string termName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
        std::string direction = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"direction") );
        std::string posxName =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x") );
        std::string posyName =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y") );
        if ((not termName.empty()) and (not direction.empty())) {
            term = new Term (cell, termName,toDirection(direction));
            term->setPosition(stoi(posxName),stoi(posyName));
           
        }else{
            std::cerr << "[ERROR] Term::fromXml(): Unknown or misplaced tag <" << nodeName
            << "> (line:" << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        }
            
    }
    return term;
}
}