/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * XML file operations.
 */

#include <zeda/zeda_xml.h>

/* convert a string allocated by libxml2 to an integer value, and free it. */
static int _zXMLStrToInt(char *str)
{
  int val;

  if( !str ) return 0;
  val = atoi( str );
  zXMLFree( str );
  return val;
}

/* convert a string allocated by libxml2 to a double-precision floating-point value, and free it. */
static double _zXMLStrToDouble(char *str)
{
  double val;

  if( !str ) return 0;
  val = atof( str );
  zXMLFree( str );
  return val;
}

/* get an integer value of a node. */
int zXMLGetInt(xmlNode *node)
{
  return _zXMLStrToInt( zXMLGetString( node ) );
}

/* find an element node. */
xmlNode *zXMLFindNodeElement(xmlNode *node, const char *name)
{
  xmlNode *np;

  zXMLForEachNode( node, np )
    if( zXMLCheckElement( np, name ) ) return np;
  return NULL;
}

/* find an attribute of a node as an integer value. */
int zXMLFindNodeAttrInt(xmlNode *node, const char *name)
{
  return _zXMLStrToInt( zXMLFindNodeAttr( node, name ) );
}

/* find an attribute of a node as a double-precision floating-point value. */
double zXMLFindNodeAttrDouble(xmlNode *node, const char *name)
{
  return _zXMLStrToDouble( zXMLFindNodeAttr( node, name ) );
}

/* get the value of an attribute as an integer value. */
int zXMLGetAttrInt(xmlAttr *attr)
{
  return _zXMLStrToInt( zXMLGetAttrVal( attr ) );
}

/* get the value of an attribute as a double-precision floating-point value. */
double zXMLGetAttrDouble(xmlAttr *attr)
{
  return _zXMLStrToDouble( zXMLGetAttrVal( attr ) );
}

/* check if the name and the value of an attribute match the given strings. */
bool zXMLCheckAttrVal(xmlAttr *attr, const char *name, const char *str)
{
  char *val;
  bool result;

  if( !zXMLCheckAttr( attr, name ) ) return false;
  if( !( val = zXMLGetAttrVal( attr ) ) ) return false;
  result = zXMLCheckStr( val, str );
  zXMLFree( val );
  return result;
}
