#ifndef  NETLIST_NET_H   
#define  NETLIST_NET_H 

#include  <libxml/xmlreader.h>
#include "XmlUtil.h"
#include <string>
#include <vector>
#pragma once 
#include "Indentation.h"
#include "Term.h"
#include "stdlib.h"



namespace Netlist{
    class Cell;
    class Node;
    class Line;
  

    class Net{
        private:
            Cell*               owner_;
            std::string         name_;
            unsigned int        id_;
            Term::Type          type_;
            std::vector<Node*>  nodes_;
            std::vector<Line*>  lines_;
        
        public:
            Net                ( Cell*, const std::string&, Term::Type );
            ~Net               ();
        
        public:
            Cell*                     getCell       () const;
            const std::string&        getName       () const;
            unsigned int              getId         () const;
            Term::Type                getType       () const;
            const std::vector<Node*>& getNodes      () const;
            Node*                     getNode       (int id);
            size_t                    getFreeNodeId () const;
            const std::vector<Line*>& getLines      () const;
            void                      toXml         (std::ostream&);
            static Net* fromXml(Cell*, xmlTextReaderPtr);
            void                      print();
        public:
            void  add                 (Line*);
            void  add                 ( Node* );
            bool  remove              ( Node* );
            bool  remove              ( Line* );
    };
    inline const std::vector<Line*>& Net::getLines () const { return lines_; }
    


}


#endif  // NETLIST_NET_H