#include <iostream>
#include <string>
#include <vector>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>

// Function to parse XML data into a tree structure
xmlDocPtr parseXml(const std::string& xmlData) {
    xmlDocPtr doc = xmlParseDoc((const xmlChar*)xmlData.c_str());
    if (doc == NULL) {
        std::cerr << "Error parsing XML data." << std::endl;
        return NULL;
    }

    return doc;
}

// Function to evaluate an XPath expression on the parsed XML tree
xmlNodeSetPtr evaluateXPath(xmlDocPtr doc, const std::string& xpathExpression) {
    xmlXPathContextPtr context = xmlXPathNewContext(doc);
    if (context == NULL) {
        std::cerr << "Error creating XPath context." << std::endl;
        return NULL;
    }

    xmlXPathObjectPtr result = xmlXPathEvalExpression((const xmlChar*)xpathExpression.c_str(), context);
    if (result == NULL) {
        std::cerr << "Error evaluating XPath expression." << std::endl;
        xmlXPathFreeContext(context);
        return NULL;
    }

    xmlNodeSetPtr nodeset = result->nodesetval;
    xmlXPathFreeObject(result);
    xmlXPathFreeContext(context);

    return nodeset;
}

// Function to print the contents of an xmlNodeSetPtr
void printNodes(xmlNodeSetPtr nodeset) {
    for (int i = 0; i < nodeset->nodeNr; i++) {
        xmlNodePtr node = nodeset->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE) {
            std::cout << "Element: " << node->name << std::endl;
        } else if (node->type == XML_TEXT_NODE) {
            std::cout << "Text: " << node->content << std::endl;
        }
    }
}

int main() {
    std::string xmlData = "<root><person><name>John</name><age>30</age></person><person><name>Jane</name><age>25</age></person></root>";
    xmlDocPtr doc = parseXml(xmlData);

    if (doc != NULL) {
        xmlNodeSetPtr nodeset = evaluateXPath(doc, "/root/person/name");
        if (nodeset != NULL) {
            printNodes(nodeset);
            xmlXPathFreeNodeSet(nodeset);
        }

        xmlFreeDoc(doc);
    }

    return 0;
}