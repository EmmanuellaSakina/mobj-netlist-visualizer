#include  <libxml/xmlreader.h>
#include "XmlUtil.h"
#include <vector>
#include "Net.h"
#include "Node.h"
#include "Line.h"
#include "Term.h"
#include "Cell.h"



namespace Netlist{
    Net :: Net( Cell* owner, const std::string& name, Term::Type type )
        :owner_(owner)
        ,name_(name)
        ,id_(owner->newNetId())
        ,type_(type)
        ,nodes_()
   { owner_->add(this); } 
    
    Net :: ~Net(){
        owner_->remove(this);
    }

    Cell* Net::getCell() const{
        return owner_;
    }
    const std::string& Net::getName       () const{
        return name_;
    }
    unsigned int Net::getId         () const{
        return id_;
    }
    Term::Type  Net::getType  () const{
        return type_;
    }
    const std::vector<Node*>&   Net::getNodes() const{
        return nodes_;
    }
    size_t Net::getFreeNodeId () const{
        for(size_t i=0;i<nodes_.size();i++){
            if(nodes_[i]==NULL){
                return i;
            }
        }
        return nodes_.size();
    }
    
    void  Net::add ( Node*node ){
        if(not node) return;
        
        size_t id = node->getId();
        if(id==Node::noid){
            id= getFreeNodeId();
            node -> setId(id);
        }
        if(id < nodes_.size() ){
            if(nodes_[id]!=NULL){
                std::cerr << "Node::add () overwhelming" << id << std::endl;
                nodes_[id]->setId(Node::noid);
            }
            nodes_[id]=node;
        }else{
            for (size_t i = nodes_.size(); i< id; ++i){ //extension du tableau 
                nodes_.push_back(NULL);
            }
        nodes_.push_back(node);
        
        }
    }
   
    void  Net::add ( Line* line ) { 
        if (line) lines_.push_back( line ); 
    }
    
    bool  Net::remove ( Node* node){
        for (size_t i=0;i<nodes_.size();i++){
            if(nodes_[i]==node) {
                nodes_[i]=NULL;
                return true;
            }
        }
        node->setId(Node::noid);
        return false;
    }

    bool  Net::remove ( Line* line ){
    
        if (line) {
            for ( std::vector<Line*>::iterator il = lines_.begin(); il != lines_.end() ; ++il ) {
                if (*il == line) {
                    lines_.erase( il );
                    return true;
                }
            }
        }
        return false;
    }

    Node*  Net::getNode(int id){
        return (getNodes()[id]);
    }
 
    void  Net::toXml ( std::ostream& stream )
    {
        stream << indent++ << "<net name=\"" << name_<<"\"" <<" type=\""<<Term::toString(type_) << "\">\n";
        for(size_t i=0;i<nodes_.size();i++){
            if(nodes_[i]!=NULL){
                nodes_[i]->toXml(stream);
            }
        }

        for(size_t i=0;i<lines_.size();i++){
            if(lines_[i]!=NULL){
                lines_[i]->toXml(stream);
            }
        }
        stream << --indent << "</net>\n";
    }

   void Net::print(){
        for(size_t i=0;i<nodes_.size();i++){

            std::cout<<(Term::toString(((dynamic_cast < const NodeTerm *>(nodes_[i]))->getTerm())->getType()))<<std::endl;
        }
    }

    Net* Net::fromXml(Cell* cell, xmlTextReaderPtr reader){
    
    const xmlChar* netTag     = xmlTextReaderConstString( reader, (const xmlChar*)"net" );
    const xmlChar* nodeTag     = xmlTextReaderConstString( reader, (const xmlChar*)"node" );
    const xmlChar* lineTag     = xmlTextReaderConstString( reader, (const xmlChar*)"line" );

    Net* net   = NULL;
    
    const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );
    
    if ( (nodeName == netTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT) ) {
        std::string netName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
        std::string typeName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"type" ) );
        if (not netName.empty() and (not typeName.empty())) {
            net = new Net(cell, netName,Term::toType(typeName));
        } else{
            return NULL;
        }
    }else{
        return NULL;
    }
            
    
   

    while(true){
        int status = xmlTextReaderRead(reader);
        if (status != 1) {
            if (status != 0) {
                std::cerr << "[ERROR] Net::fromXml(): Unexpected termination of the XML parser." << std::endl;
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

        if( (nodeName == netTag) and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT) ) {
            break;       
        }
        if(nodeName == nodeTag ){
            if (!(Node::fromXml(net,reader))){
                break;
            }
        }else{
            if(nodeName == lineTag){
               if (!(Line::fromXml(net,reader))){
                    break;
                } 
            }
        }
    }
    
    return net;
  }


}

