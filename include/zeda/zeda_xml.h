/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_xml.h
 * \brief XML file operations.
 * \author Zhidao
 */

#ifndef __ZEDA_XML_H__
#define __ZEDA_XML_H__

#ifndef __KERNEL__

#include <zeda/zeda_misc.h>
#include <libxml/parser.h>

__BEGIN_DECLS

/* check if the compiled and linked versions match. */
#define zXMLInit()                LIBXML_TEST_VERSION

/*! \brief free a string allocated by libxml2.
 *
 * zXMLFree() frees a string returned by zXMLGetString(), zXMLGetContent(), zXMLFindNodeAttr()
 * and zXMLGetAttrVal().
 */
#define zXMLFree(str)             xmlFree( str )

/* strings */

#define zXMLCheckStr(str1,str2)   ( strcmp( (char*)(str1), (str2) ) == 0 )

/*! \brief get a string of a node.
 *
 * zXMLGetString() returns a string of the list of nodes beginning with \a node.
 * zXMLGetContent() returns the content of \a node.
 * zXMLGetInt() returns an integer value converted from the string returned by zXMLGetString().
 * \return
 * zXMLGetString() and zXMLGetContent() return a newly allocated string, which has to be freed by
 * zXMLFree(). They return the null pointer if \a node has no string.
 * zXMLGetInt() returns 0 if \a node has no string.
 */
#define zXMLGetString(node)       ( (char *)xmlNodeListGetString( (node)->doc, node, 1 ) )
#define zXMLGetContent(node)      ( (char *)xmlNodeGetContent( node ) )
__ZEDA_EXPORT int zXMLGetInt(xmlNode *node);

/* nodes & elements */

#define zXMLForEachNode(node,np) \
  for( (np)=(node); (np); (np)=(np)->next )

#define zXMLCheckElement(node,str) \
  ( (node)->type == XML_ELEMENT_NODE && zXMLCheckStr( (node)->name, str ) )

#define zXMLCheckElementAndExec(node,name,op) \
  if( zXMLCheckElement(node,name) ){ if( !op ) return false; }

__ZEDA_EXPORT xmlNode *zXMLFindNodeElement(xmlNode *node, const char *name);

/*! \brief find an attribute of a node.
 *
 * zXMLFindNodeAttr() finds an attribute named \a name of a node \a node, and returns its value.
 * zXMLFindNodeAttrInt() and zXMLFindNodeAttrDouble() return the value converted to an integer value
 * and a double-precision floating-point value, respectively.
 * \return
 * zXMLFindNodeAttr() returns a newly allocated string, which has to be freed by zXMLFree().
 * It returns the null pointer if \a node does not have the attribute.
 * zXMLFindNodeAttrInt() and zXMLFindNodeAttrDouble() return 0 if \a node does not have the attribute.
 */
#define zXMLFindNodeAttr(node,name) ( (char *)xmlGetProp( node, (xmlChar*)name ) )
__ZEDA_EXPORT int zXMLFindNodeAttrInt(xmlNode *node, const char *name);
__ZEDA_EXPORT double zXMLFindNodeAttrDouble(xmlNode *node, const char *name);

#define zXMLAddNodeAttr(node,name,val)     xmlNewProp( node, (xmlChar *)name, (xmlChar *)val )
#define zXMLReplaceNodeAttr(node,name,val) xmlSetProp( node, (xmlChar *)name, (xmlChar *)val )

/* attributes */

/*! \brief get the value of an attribute.
 *
 * zXMLGetAttrVal() returns the value of an attribute \a attr.
 * zXMLGetAttrInt() and zXMLGetAttrDouble() return the value converted to an integer value and a
 * double-precision floating-point value, respectively.
 * \return
 * zXMLGetAttrVal() returns a newly allocated string, which has to be freed by zXMLFree().
 * It returns the null pointer if \a attr has no value.
 * zXMLGetAttrInt() and zXMLGetAttrDouble() return 0 if \a attr has no value.
 */
#define zXMLGetAttrVal(attr)         ( (char *)xmlNodeListGetString( (attr)->doc, (attr)->children, 1 ) )
__ZEDA_EXPORT int zXMLGetAttrInt(xmlAttr *attr);
__ZEDA_EXPORT double zXMLGetAttrDouble(xmlAttr *attr);

#define zXMLForEachAttr(node,attr) \
  for( (attr)=(node)->properties; (attr); (attr)=(attr)->next )

#define zXMLCheckAttr(attr,str)      zXMLCheckStr( (attr)->name, str )

#define zXMLCheckAttrAndExec(attr,str,op) \
  if( zXMLCheckStr( (attr)->name, str ) ){ (op); }

/*! \brief check if the name and the value of an attribute match the given strings.
 *
 * zXMLCheckAttrVal() checks if the name of an attribute \a attr is \a name and its value is \a str.
 * \return
 * zXMLCheckAttrVal() returns the true value if both match. Otherwise, it returns the false value.
 */
__ZEDA_EXPORT bool zXMLCheckAttrVal(xmlAttr *attr, const char *name, const char *str);

__END_DECLS

#endif /* __KERNEL__ */

#endif /* __ZEDA_XML_H__ */
