
#include  <libxml/xmlreader.h>
#include "XmlUtil.h"
#include <vector>
#include "Instance.h"
#include "Point.h"
#include "Term.h"
#include "Net.h"
#include "Cell.h"
#include "Symbol.h"
#include "Shape.h"






namespace Netlist{
    Instance::Instance      ( Cell* owner, Cell* model, const std::string& name )
            :owner_(owner)
            ,masterCell_(model)
            ,name_(name)
            ,terms_()
            ,position_()
    {
        for (size_t i=0;i < (masterCell_->getTerms()).size();i++){
            new Term(this,(masterCell_->getTerms())[i]);
        }
         owner_->add(this);
        
    }
    Instance::~Instance(){
        for(size_t i=0;i < terms_.size();i++){
            delete (terms_[i]);
        }
        owner_->remove(this);
        
    }

    const std::string&  Instance::getName () const{
        return name_;
    }
    Cell* Instance:: getMasterCell () const{
        return masterCell_;
    }
    Cell* Instance::getCell () const{
        return owner_;
    }

    const std::vector<Term*>& Instance::getTerms() const{
        return terms_;
    }
    
    Term* Instance::getTerm ( const std::string& name ) const {
        for (std:: vector<Term*>::const_iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
            if ((*iterm)->getName() == name)  return *iterm;
        }
    return NULL;
    }
    
    Point Instance::getPosition   () const{
        return position_;
    }
    bool  Instance::connect ( const std::string& name, Net* net ){
        Term* term = getTerm( name );
        if (term == NULL){
            return false;
        } 
        term->setNet( net );
        return true;
    }
    
    void  Instance::add ( Term* term ){
        if (getTerm(term->getName())) {
            std::cerr << "[ERROR] Attemp to add duplicated terminal <" << term->getName() << ">." << std::endl;
        exit( 1 );
        }
        terms_.push_back( term );
    }
    
    void  Instance::remove ( Term* term ){
        for ( std::vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
            if (*iterm == term) terms_.erase( iterm );
        }
    }
    
    void  Instance::setPosition   ( const Point& point){
        position_=Point(point.getX(),point.getY());
        Symbol* symbol = masterCell_->getSymbol();
        for ( std::vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
            TermShape * termShape = symbol->getTermShape (*iterm);
            Point* pos = new Point (termShape->getX(),termShape->getY());
            (*iterm)->setPosition(pos->translate(point));
        }

    }
    
    void  Instance::setPosition   ( int x, int y ){ 
        position_=Point(x,y);
        

    }
    void  Instance::toXml (std:: ostream& stream )
    {
        stream << indent << "<instance name=\"" << name_ << "\""<<" mastercell=\""<<masterCell_->getName()<<"\""<<" x=\""<<position_.getX()<<"\""<<" y=\""<<position_.getY()<<"\"/>\n";
    }

    Instance* Instance::fromXml(Cell*cell , xmlTextReaderPtr reader){
        const xmlChar* InstanceTag     = xmlTextReaderConstString( reader, (const xmlChar*)"instance" );
  
  
    Instance* instance   = NULL;
    const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

    if ( (nodeName == InstanceTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
        std::string instanceName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
        std::string masterCellName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"mastercell") );
        std::string posxName =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"x") );
        std::string posyName =  xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"y") );
        
        if ((not instanceName.empty()) and (not masterCellName.empty()) ) {
            
            Cell* masterCell = Cell::find(masterCellName);
            if( masterCell == NULL ){
                masterCell = Cell::load(masterCellName);
            }
                instance = new Instance (cell, masterCell,instanceName );
                instance->setPosition(stoi(posxName),stoi(posyName));
            
            
        }else{
            std::cerr << "[ERROR] Instance::fromXml(): Unknown or misplaced tag <" << nodeName
            << "> (line:" << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        }
        
    }
    return instance;
    }
}
