#include <zeda/zeda.h>
#include <type_traits>

struct node_data_t{ int id; };
struct edge_data_t{ double cost; };
ZEDA_DEF_GRAPH_CLASS( node_t, edge_t, node_data_t, edge_data_t );

static int node_destroy_count = 0, edge_destroy_count = 0;
static void node_destroy(zGraphNode *){ node_destroy_count++; }
static void edge_destroy(zGraphEdge *){ edge_destroy_count++; }

/* square 0-1-2-3 with a diagonal 0-2 */
static void build(zGraph *graph, node_t *node[4])
{
  for( int i=0; i<4; i++ ){
    node[i] = node_t::add( graph );
    node[i]->data.id = i;
  }
  node[0]->connect( graph, node[1] )->data.cost = 1;
  node[1]->connect( graph, node[2] )->data.cost = 1;
  node[2]->connect( graph, node[3] )->data.cost = 1;
  node[3]->connect( graph, node[0] )->data.cost = 1;
  node[0]->connect( graph, node[2] )->data.cost = 3;
}

void assert_graph()
{
  node_t *node[4];
  edge_t *edge;
  bool result;

  {
    zGraph graph( false, node_destroy, edge_destroy );
    build( &graph, node );
    result = !graph.isDirected() && graph.nodeNum() == 4 && graph.edgeNum() == 5 &&
      node[0]->outNum() == 2 && node[0]->inNum() == 1 && node[0]->degree() == 3;
    zAssert( C++::zGraph (constructor, add, connect), result );

    edge = node[0]->findEdge( &graph, node[2] );
    result = edge && edge->tail() == node[0] && edge->head() == node[2] && edge->other( node[2] ) == node[0] && edge->data.cost == 3 &&
      node[2]->findEdge( &graph, node[0] ) == edge && /* undirected */
      (edge_t *)graph.findEdge( node[2]->base(), node[0]->base() ) == edge;
    zAssert( C++::zGraph (findEdge, tail, head, other), result );

    graph.deleteEdge( edge->base() );
    graph.deleteNode( node[3]->base() );
    result = graph.nodeNum() == 3 && graph.edgeNum() == 2 && node[0]->degree() == 1 && !node[0]->findEdge( &graph, node[2] ) &&
      node_destroy_count == 1 && edge_destroy_count == 3;
    zAssert( C++::zGraph (deleteEdge, deleteNode), result );

    graph.init( true, node_destroy, edge_destroy ); /* the previous graph is destroyed */
    result = graph.isDirected() && graph.nodeNum() == 0 && node_destroy_count == 4 && edge_destroy_count == 5;
    zAssert( C++::zGraph (init), result );

    build( &graph, node );
    result = node[0]->findEdge( &graph, node[3] ) == NULL && node[3]->findEdge( &graph, node[0] ) != NULL; /* directed */
    zAssert( C++::zGraph (directed), result );

    graph.destroy();
    graph.destroy(); /* twice */
    result = graph.nodeNum() == 0 && graph.edgeNum() == 0;
    zAssert( C++::zGraph (destroy), result );
    build( &graph, node ); /* to be destroyed by the destructor */
    node_destroy_count = edge_destroy_count = 0;
  }
  zAssert( C++::zGraph (destructor), node_destroy_count == 4 && edge_destroy_count == 5 );
}

void assert_graph_copy()
{
  zAssert( C++::zGraph (copy not available),
    !std::is_copy_constructible<zGraph>::value && !std::is_copy_assignable<zGraph>::value );
}

int main()
{
  assert_graph();
  assert_graph_copy();
  return EXIT_SUCCESS;
}
