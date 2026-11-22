#include <string>
#include <vector>

namespace Graph {

	struct Edge {
		int from;
		int to;
		int weight;
	};

	struct AdjNode {
		int to;
		int weight;
	};
}
 
namespace Dec {
	std::vector<int> Dec(const std::vector<Graph::Edge>& Graph, int firstEdge);
	std::vector<int> DecAdjList(const std::vector<std::vector<Graph::AdjNode>>& AdjList, int firstEdge);
	std::vector<int> DecMatrix(const std::vector<std::vector<int>>& Matrix, int firstEdge);
}