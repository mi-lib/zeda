#include <zeda/zeda.h>

/* replace zAlloc in the functions generated in this file to emulate failures of memory allocation */
static bool alloc_fail = false;
#undef zAlloc
#define zAlloc(type,nmemb) ( alloc_fail ? NULL : (type *)calloc( (nmemb), sizeof(type) ) )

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

void assert_heap_empty(void)
{
  Tree tree, *node;
  int val = 1;
  bool result;

  TreeInit( &tree );
  result = TreeGetHeap( &tree, TreeComp, NULL ) == NULL && tree.size == 0;
  TreeAddHeap( &tree, &val, TreeComp, NULL );
  if( !( node = TreeGetHeap( &tree, TreeComp, NULL ) ) || node->data != val ) result = false;
  free( node );
  if( TreeGetHeap( &tree, TreeComp, NULL ) || tree.size != 0 ) result = false;
  zAssert( zHeapClass (GetHeap from an empty heap), result );
}

void assert_heap_alloc_failure(void)
{
  Tree tree, *node;
  int val;
  bool result = true;

  TreeInit( &tree );
  zEchoOff();
  alloc_fail = true;
  val = 1;
  if( TreeAddHeap( &tree, &val, TreeComp, NULL ) || !zTreeIsEmpty( &tree ) ) result = false;
  alloc_fail = false;
  for( val=3; val>0; val-- ) TreeAddHeap( &tree, &val, TreeComp, NULL );
  alloc_fail = true;
  val = 0;
  if( TreeAddHeap( &tree, &val, TreeComp, NULL ) || tree.size != 3 ) result = false;
  alloc_fail = false;
  zEchoOn();
  for( val=1; val<=3; val++ ){
    if( !( node = TreeGetHeap( &tree, TreeComp, NULL ) ) || node->data != val ) result = false;
    free( node );
  }
  if( !zTreeIsEmpty( &tree ) ) result = false;
  zAssert( zHeapClass (AddHeap in failure of memory allocation), result );
}

/* a heap of pointers, where the data type is directly given as a pointer type */
ZEDA_DEF_HEAP_CLASS( , PTree, int* )
ZEDA_DEF_HEAP_CLASS_METHOD( PTree, int*, NULL, NULL )

int PTreeComp(PTree *node1, PTree *node2, void *util)
{
  return *node1->data <= *node2->data ? 1 : 0;
}

void assert_heap_pointer(void)
{
  PTree tree, *node;
  int val[] = { 3, 1, 4, 0, 2 };
  int *ptr[] = { &val[3], &val[1], &val[4], &val[0], &val[2] }; /* in the ascending order */
  int *vp;
  int i;
  bool result = true;

  PTreeInit( &tree );
  for( i=0; i<5; i++ ){
    vp = &val[i];
    PTreeAddHeap( &tree, &vp, PTreeComp, NULL );
  }
  for( i=0; i<5; i++ ){
    if( !( node = PTreeGetHeap( &tree, PTreeComp, NULL ) ) || node->data != ptr[i] ) result = false;
    free( node );
  }
  zAssert( zHeapClass (pointer type), result );
}

int main(int argc, char *argv[])
{
  zRandInit();
  assert_heap();
  assert_heapify();
  assert_heap_empty();
  assert_heap_alloc_failure();
  assert_heap_pointer();
  assert_tree_destroy();
  return 0;
}
