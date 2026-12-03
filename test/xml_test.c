#include <zeda/zeda.h>

#ifdef __ZEDA_USE_LIBXML
static const char xml_src[] =
  "<?xml version=\"1.0\"?>\n"
  "<root>\n"
  "  <item id=\"3\" weight=\"1.5\" name=\"foo\" empty=\"\">12</item>\n"
  "</root>\n";

void assert_xml(void)
{
  xmlDoc *doc;
  xmlNode *root, *item;
  xmlAttr *attr;
  char *str;
  bool result_attr_int = false, result_attr_double = false, result_attr_empty = false;

  doc = xmlReadMemory( xml_src, sizeof(xml_src)-1, NULL, NULL, 0 );
  root = xmlDocGetRootElement( doc );
  item = zXMLFindNodeElement( root->children, "item" );
  zAssert( zXMLFindNodeElement, item != NULL );
  zAssert( zXMLGetInt, zXMLGetInt( item->children ) == 12 );
  str = zXMLGetString( item->children );
  zAssert( zXMLGetString, zXMLCheckStr( str, "12" ) );
  zXMLFree( str );
  str = zXMLGetContent( item );
  zAssert( zXMLGetContent, zXMLCheckStr( str, "12" ) );
  zXMLFree( str );
  str = zXMLFindNodeAttr( item, "name" );
  zAssert( zXMLFindNodeAttr, zXMLCheckStr( str, "foo" ) );
  zXMLFree( str );
  zAssert( zXMLFindNodeAttr (null case), zXMLFindNodeAttr( item, "none" ) == NULL );
  zAssert( zXMLFindNodeAttrInt, zXMLFindNodeAttrInt( item, "id" ) == 3 );
  zAssert( zXMLFindNodeAttrInt (null case), zXMLFindNodeAttrInt( item, "none" ) == 0 );
  zAssert( zXMLFindNodeAttrDouble, zXMLFindNodeAttrDouble( item, "weight" ) == 1.5 );
  zAssert( zXMLFindNodeAttrDouble (null case), zXMLFindNodeAttrDouble( item, "none" ) == 0 );
  zXMLForEachAttr( item, attr ){
    if( zXMLCheckAttr( attr, "id" ) ) result_attr_int = zXMLGetAttrInt( attr ) == 3;
    if( zXMLCheckAttr( attr, "weight" ) ) result_attr_double = zXMLGetAttrDouble( attr ) == 1.5;
    if( zXMLCheckAttr( attr, "empty" ) )
      result_attr_empty = zXMLGetAttrInt( attr ) == 0 && zXMLGetAttrDouble( attr ) == 0;
  }
  zAssert( zXMLGetAttrInt, result_attr_int );
  zAssert( zXMLGetAttrDouble, result_attr_double );
  zAssert( zXMLGetAttrInt + zXMLGetAttrDouble (empty value), result_attr_empty );
  attr = item->properties; /* id="3" */
  zAssert( zXMLCheckAttrVal,
    zXMLCheckAttrVal( attr, "id", "3" ) &&
    !zXMLCheckAttrVal( attr, "id", "4" ) &&
    !zXMLCheckAttrVal( attr, "name", "3" ) );
  xmlFreeDoc( doc );
  xmlCleanupParser();
}
#endif /* __ZEDA_USE_LIBXML */

int main(void)
{
#ifdef __ZEDA_USE_LIBXML
  zXMLInit();
  assert_xml();
#endif /* __ZEDA_USE_LIBXML */
  return EXIT_SUCCESS;
}
