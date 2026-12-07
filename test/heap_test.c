#include <zeda/zeda.h>

ZEDA_DEF_HEAP_CLASS( ,Tree, int )
ZEDA_DEF_HEAP_CLASS_METHOD( Tree, int, NULL, NULL )

#if 0
void TreeNodePrint(Tree *node, int indent)
{
  printf( "%*d\n", indent, node->data );
  if( node->child[0] ) TreeNodePrint( node->child[0], indent+2 );
  if( node->child[1] ) TreeNodePrint( node->child[1], indent+2 );
}

void TreePrint(Tree *tree)
{
  if( !zTreeIsEmpty( tree ) )
    TreeNodePrint( tree->child[0], 0 );
}
#endif

int TreeComp(Tree *node1, Tree *node2, void *util)
{
  return node1->data <= node2->data ? 1 : 0;
}

/* a tree whose root has both branches */
ZEDA_DEF_TREE_CLASS( , CTree, int )

static int ctree_destroy_count = 0;
static void ctree_data_destroy(int *data){ ctree_destroy_count++; }

ZEDA_DEF_TREE_CLASS_METHOD( CTree, int, NULL, ctree_data_destroy )

void assert_tree_destroy(void)
{
  CTree root;
  int i;
  bool result = true;

  CTreeInit( &root );
  /* root -> child[0] -> child[0], and root -> child[1] -> child[1] */
  for( i=0; i<2; i++ ){
    if( !( root.child[i] = CTreeNodeAlloc( &i ) ) ||
        !( root.child[i]->child[i] = CTreeNodeAlloc( &i ) ) ){
      ZALLOCERROR();
      exit( EXIT_FAILURE );
    }
    root.child[i]->parent = &root;
    root.child[i]->child[i]->parent = root.child[i];
  }
  ctree_destroy_count = 0;
  CTreeDestroy( &root );
  if( ctree_destroy_count != 4 || root.child[0] || root.child[1] ) result = false;
  zAssert( ZEDA_DEF_TREE_CLASS (destroy), result );
}

#define N 10000

bool check_heap(Tree *tree)
{
  Tree *node;
  int prev;
  bool result = true;

  prev = ( node = TreeGetHeap( tree, TreeComp, NULL ) )->data;
  free( node );
  while( !zTreeIsEmpty( tree ) ){
    if( ( node = TreeGetHeap( tree, TreeComp, NULL ) )->data < prev ) result = false;
    free( node );
  }
  TreeDestroy( tree );
  return result;
}

void assert_heap(void)
{
  Tree tree;
  int i, val;

  TreeInit( &tree );
  for( i=0; i<N; i++ ){
    val = zRandI(0,10);
    TreeAddHeap( &tree, &val, TreeComp, NULL );
  }
  zAssert( zHeapClass, check_heap( &tree ) );
}

void assert_heapify(void)
{
  Tree tree;
  int i, val;

  TreeInit( &tree );
  for( i=0; i<N; i++ ){
    val = zRandI(0,10);
    TreeAddComplete( &tree, &val );
  }
  TreeHeapify( &tree, TreeComp, NULL );
  zAssert( zHeapClass (Heapify), check_heap( &tree ) );
}

int main(int argc, char *argv[])
{
  zRandInit();
  assert_heap();
  assert_heapify();
  assert_tree_destroy();
  return 0;
}
