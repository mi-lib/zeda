#include <zeda/zeda.h>

typedef struct{ int id; } node_data_t;
typedef struct{ double cost; } edge_data_t;
ZEDA_DEF_GRAPH_CLASS( node_t, edge_t, node_data_t, edge_data_t );

int node_destroy_count = 0, edge_destroy_count = 0;
void node_destroy(zGraphNode *node){ node_destroy_count++; }
void edge_destroy(zGraphEdge *edge){ edge_destroy_count++; }

node_t *add_node(zGraph *graph, int id)
{
  node_t *node;

  if( ( node = zGraphAddNode( graph, node_t ) ) ) node->data.id = id;
  return node;
}

edge_t *connect(zGraph *graph, node_t *n1, node_t *n2, double cost)
{
  edge_t *edge;

  if( ( edge = zGraphConnect( graph, edge_t, n1, n2 ) ) ) edge->data.cost = cost;
  return edge;
}

#define N 4

/* 1->2, 1->3, 2->4, 3->4, 4->4 (self-loop) */
bool build(zGraph *graph, bool directed, node_t *node[N], edge_t *edge[5])
{
  int i;

  zGraphInit( graph, directed, node_destroy, edge_destroy );
  for( i=0; i<N; i++ )
    if( !( node[i] = add_node( graph, i+1 ) ) ) return false;
  return ( edge[0] = connect( graph, node[0], node[1], 10 ) ) &&
         ( edge[1] = connect( graph, node[0], node[2], 20 ) ) &&
         ( edge[2] = connect( graph, node[1], node[3], 10 ) ) &&
         ( edge[3] = connect( graph, node[2], node[3],  5 ) ) &&
         ( edge[4] = connect( graph, node[3], node[3],  1 ) ) ? true : false;
}

/* sum of ids of neighbors of a node through outgoing and incoming edges */
int neighbor_id_sum(node_t *node)
{
  zGraphHalf *half;
  int sum = 0;

  zGraphNodeForEachOut( node, half ) sum += zGraphOutNeighbor( half, node_t )->data.id;
  zGraphNodeForEachIn( node, half )  sum += zGraphInNeighbor( half, node_t )->data.id;
  return sum;
}

/* sum of costs of edges connected to a node */
double edge_cost_sum(node_t *node)
{
  zGraphHalf *half;
  double sum = 0;

  zGraphNodeForEachOut( node, half ) sum += zGraphOutEdge( half, edge_t )->data.cost;
  zGraphNodeForEachIn( node, half )  sum += zGraphInEdge( half, edge_t )->data.cost;
  return sum;
}

void assert_graph_build(void)
{
  zGraph graph;
  node_t *node[N], *np;
  edge_t *edge[5], *ep;
  int i, id_sum;
  double cost_sum;
  bool result;

  result = build( &graph, false, node, edge ) &&
    !graph.directed && zGraphNodeNum(&graph) == N && zGraphEdgeNum(&graph) == 5;
  for( i=0; i<N; i++ )
    if( zGraphNodeBase(node[i])->_work ) result = false;
  zAssert( zGraphInit + zGraphAddNode + zGraphConnect, result );

  id_sum = 0; i = 0;
  zGraphForEachNode( &graph, node_t, np ){ id_sum += np->data.id; i++; }
  cost_sum = 0;
  zGraphForEachEdge( &graph, edge_t, ep ) cost_sum += ep->data.cost;
  zAssert( zGraphForEachNode + zGraphForEachEdge, i == N && id_sum == 10 && cost_sum == 46 );

  result = zGraphEdgeTail( edge[1], node_t ) == node[0] && zGraphEdgeHead( edge[1], node_t ) == node[2] &&
    zGraphEdgeOther( edge[1], node[0], node_t ) == node[2] && zGraphEdgeOther( edge[1], node[2], node_t ) == node[0] &&
    zGraphEdgeOther( edge[4], node[3], node_t ) == node[3];
  zAssert( zGraphEdgeTail + zGraphEdgeHead + zGraphEdgeOther, result );

  result = zGraphNodeOutNum(node[0]) == 2 && zGraphNodeInNum(node[0]) == 0 && zGraphNodeDegree(node[0]) == 2 &&
    zGraphNodeOutNum(node[3]) == 1 && zGraphNodeInNum(node[3]) == 3 && zGraphNodeDegree(node[3]) == 4;
  zAssert( zGraphNodeOutNum + zGraphNodeInNum + zGraphNodeDegree, result );

  result = neighbor_id_sum( node[0] ) == 5 && neighbor_id_sum( node[3] ) == 2+3+4+4 &&
    edge_cost_sum( node[0] ) == 30 && edge_cost_sum( node[3] ) == 10+5+1+1;
  zAssert( zGraphNodeForEachOut/In + zGraphOut/InEdge + zGraphOut/InNeighbor, result );

  result = zGraphFindEdge( &graph, edge_t, node[0], node[2] ) == edge[1] &&
    zGraphFindEdge( &graph, edge_t, node[2], node[0] ) == edge[1] &&
    zGraphFindEdge( &graph, edge_t, node[3], node[3] ) == edge[4] &&
    zGraphFindEdge( &graph, edge_t, node[0], node[3] ) == NULL;
  zAssert( zGraphFindEdge (undirected), result );

  zGraphDestroy( &graph );
  result = zGraphNodeNum(&graph) == 0 && zGraphEdgeNum(&graph) == 0 && node_destroy_count == N && edge_destroy_count == 5;
  zGraphDestroy( &graph ); /* twice */
  result = result && node_destroy_count == N && edge_destroy_count == 5;
  zAssert( zGraphDestroy, result );
  node_destroy_count = edge_destroy_count = 0;
}

void assert_graph_directed(void)
{
  zGraph graph;
  node_t *node[N];
  edge_t *edge[5];
  bool result;

  result = build( &graph, true, node, edge ) &&
    zGraphFindEdge( &graph, edge_t, node[0], node[2] ) == edge[1] &&
    zGraphFindEdge( &graph, edge_t, node[2], node[0] ) == NULL &&
    zGraphFindEdge( &graph, edge_t, node[3], node[3] ) == edge[4];
  zAssert( zGraphFindEdge (directed), result );
  zGraphDestroy( &graph );
  node_destroy_count = edge_destroy_count = 0;
}

void assert_graph_delete(void)
{
  zGraph graph;
  node_t *node[N], *np;
  edge_t *edge[5], *ep;
  zGraphNode *nnext;
  zGraphEdge *enext;
  bool result;

  build( &graph, false, node, edge );
  zGraphDeleteEdge( &graph, edge[0] );
  result = zGraphEdgeNum(&graph) == 4 && edge_destroy_count == 1 &&
    zGraphNodeOutNum(node[0]) == 1 && zGraphNodeInNum(node[1]) == 0 &&
    !zGraphFindEdge( &graph, edge_t, node[0], node[1] );
  zAssert( zGraphDeleteEdge, result );

  zGraphDeleteNode( &graph, node[3] ); /* edges 2->4, 3->4 and 4->4 are also deleted */
  result = zGraphNodeNum(&graph) == 3 && zGraphEdgeNum(&graph) == 1 && node_destroy_count == 1 && edge_destroy_count == 4 &&
    zGraphNodeDegree(node[1]) == 0 && zGraphNodeDegree(node[2]) == 1;
  zAssert( zGraphDeleteNode, result );

  zGraphSafeForEachNode( &graph, node_t, np, nnext )
    if( zGraphNodeDegree( np ) == 0 ) zGraphDeleteNode( &graph, np );
  result = zGraphNodeNum(&graph) == 2 && node_destroy_count == 2;
  zGraphForEachNode( &graph, node_t, np )
    if( np == node[1] ) result = false;
  zAssert( zGraphSafeForEachNode, result );

  connect( &graph, node[2], node[0], 30 );
  zGraphSafeForEachEdge( &graph, edge_t, ep, enext )
    zGraphDeleteEdge( &graph, ep );
  result = zGraphEdgeNum(&graph) == 0 && edge_destroy_count == 6 &&
    zGraphNodeDegree(node[0]) == 0 && zGraphNodeDegree(node[2]) == 0;
  zAssert( zGraphSafeForEachEdge, result );

  zGraphDestroy( &graph );
  node_destroy_count = edge_destroy_count = 0;
}

int main(void)
{
  assert_graph_build();
  assert_graph_directed();
  assert_graph_delete();
  return EXIT_SUCCESS;
}
