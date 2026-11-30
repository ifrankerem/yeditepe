#include "Graph.h"
#include "Student.h"
#include <cstddef>
#include <iostream>
#include <queue>
#include <stack>
#include <utility>
#include <vector>

// ====================================================================
//              PROVIDED FUNCTIONS - READY, DO NOT CHANGE
// ====================================================================

bool contains(const vector<int>& list, int id) {
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i] == id) {
            return true;
        }
    }
    return false;
}


int Graph::indexOf(int id) const {
    for (int i = 0; i < SIZE; i++) {
        if (STUDENTS[i].first == id) {
            return i;
        }
    }
    return -1;
}

// Adds the student to STUDENTS. Used by buildNetwork.
void Graph::addStudent(const Student& student) {
    if (indexOf(student.getId()) != -1) {
        return;                          // ID already used
    }
    STUDENTS.push_back(make_pair(student.getId(), student));
    SIZE++;
}

const Student* Graph::getStudent(int id) const {
    int i = indexOf(id);
    if (i == -1) {
        return nullptr;
    }
    return &STUDENTS[i].second;
}

int Graph::getSize() const {
    return SIZE;
}

// Adds the friendship to both friend lists. Used by buildNetwork.
bool Graph::addFriendship(int id1, int id2) {
    int i = indexOf(id1);
    int j = indexOf(id2);
    if (i == -1 || j == -1 || i == j || STUDENTS[i].second.isFriend(id2)) {
        return false;                    // invalid, same student or already friends
    }
    STUDENTS[i].second.addFriend(id2);
    STUDENTS[j].second.addFriend(id1);
    return true;
}

// Prints every student with their friends (menu options 1 and 2).
// The order comes from YOUR bfs or dfs (Question 1): first the group of
// startId, then every group that is not printed yet. Until bfs and dfs
// are written, nothing is printed.
void Graph::printNetwork(int startId, bool useDfs) const {
    vector<bool> printed(SIZE, false);
    vector<int> starts;                  // startId first, then everyone in order
    starts.push_back(startId);
    for (int i = 0; i < SIZE; i++) {
        starts.push_back(STUDENTS[i].first);
    }

    bool firstGroup = true;
    for (size_t s = 0; s < starts.size(); s++) {
        int pos = indexOf(starts[s]);
        if (pos == -1 || printed[pos]) {
            continue;
        }
        vector<int> order = useDfs ? dfs(starts[s]) : bfs(starts[s]);
        if (order.empty()) {
            continue;
        }
        if (!firstGroup) {
            cout << endl;                // blank line between groups
        }
        firstGroup = false;
        for (size_t k = 0; k < order.size(); k++) {
            int i = indexOf(order[k]);
            if (i == -1 || printed[i]) {
                continue;
            }
            printed[i] = true;
            const Student& st = STUDENTS[i].second;
            const vector<int>& friends = st.getFriends();
            cout << STUDENTS[i].first << " " << st.getName() << " (" << friends.size() << "):";
            for (size_t f = 0; f < friends.size(); f++) {
                cout << " " << getStudent(friends[f])->getName();
            }
            cout << endl;
        }
    }
}

// ====================================================================
//              FRIENDSHIP QUESTIONS - YOUR CODE GOES HERE
// ====================================================================

// Question 1: BFS visits the start, then everyone 1 step away, then 2 steps...
// order is the result and also the list of visited students.
vector<int> Graph::bfs(int startId) const {

    vector<int> order;
    if (getStudent(startId) == nullptr) return order;
    std::queue<int> q;
    q.push(startId);
    order.push_back(startId);
    while(!q.empty())
    {
    	int w;
     	w = q.front();
     	q.pop();

      	int index = indexOf(w);
  		std::vector<int> friend_list;
  		friend_list = STUDENTS[index].second.getFriends();
   		for(size_t i = 0; i < friend_list.size();i++)
  		{
		   	if (!contains(order, friend_list[i])) // order icinde var mi
		    {
		        order.push_back(friend_list[i]);
		        q.push(friend_list[i]);
		    }
       	}
    }
    return order;
}

// Question 1: DFS goes as deep as possible through the first unvisited
// friend before coming back to try the next one.
vector<int> Graph::dfs(int startId) const {
    vector<int> order;
    if (getStudent(startId) == nullptr) return order;
    std::stack<int> s;
    s.push(startId);

    while(!s.empty())
    {
    	int w = s.top();
     	s.pop();
     	int index = indexOf(w);
 	   	if (contains(order, w)) // order icinde var mi
      		continue;
      	order.push_back(w);
 		std::vector<int> friend_list;
 		friend_list = STUDENTS[index].second.getFriends();
   		for (int i = (int)friend_list.size() - 1; i >= 0; i--)
     	{
		     if(!contains(order, friend_list[i]))
				s.push(friend_list[i]);
	     }
    }

    return order;
}

void Graph::dfsVisit(int id, vector<int>& order) const {
    // TODO
}

// Question 2: The most popular student is the vertex with the highest degree.
int Graph::mostPopular() const {
    int best = -1;
    int bestCount = -1;
    for (int i = 0; i < SIZE; i++) {
        int count = STUDENTS[i].second.getFriends().size();
        if (count > bestCount) {          // ">" keeps the first one on a tie
            bestCount = count;
            best = STUDENTS[i].first;
        }
    }
    return best;
}

// Question 3: Mutual friends are the common neighbors of two vertices.
vector<int> Graph::mutualFriends(int id1, int id2) const {
    vector<int> result;
    const Student* a = getStudent(id1);
    const Student* b = getStudent(id2);
    if (a == nullptr || b == nullptr) {
        return result;
    }
    const vector<int>& friends = a->getFriends();
    for (size_t k = 0; k < friends.size(); k++) {
        if (b->isFriend(friends[k])) {
            result.push_back(friends[k]);
        }
    }
    return result;
}

// Question 4: Friend groups are the connected components.
// One bfs from a student returns that student's whole group.
int Graph::countGroups() const {
    vector<int> seen;
    int groups = 0;
    for (int i = 0; i < SIZE; i++) {
        int id = STUDENTS[i].first;
        if (!contains(seen, id)) {
            groups++;                    // a new group starts here
            vector<int> group = bfs(id);
            for (int g : group) {
                seen.push_back(g);
            }
        }
    }
    return groups;
}

// Question 5: Suggestions are the vertices at distance exactly 2.
vector<int> Graph::suggestFriends(int id) const {
    vector<int> result;
    const Student* s = getStudent(id);
    if (s == nullptr) {
        return result;
    }
    for (int f : s->getFriends()) {                       // each friend f
        for (int candidate : getStudent(f)->getFriends()) {  // each friend of f
            if (candidate != id && !s->isFriend(candidate) && !contains(result, candidate)) {
                result.push_back(candidate);
            }
        }
    }
    return result;
}

// ====================================================================
//          EXTRA PRACTICE QUESTIONS - YOUR CODE GOES HERE
// ====================================================================

// Question 6: Return true if the two students are in the same friend group,
// that is, if there is a chain of friends from id1 to id2.
// A student is in the same group as themselves.
// Return false if an ID is invalid.
// Graph idea: bfs(id1) returns id1's whole group.
bool Graph::sameGroup(int id1, int id2) const {

	std::vector<int> b = bfs(id1);
	if(contains(b, id2))
		return true;

    return false;
}

// Question 7: Write DFS again, without recursion, using a stack<int>.
// It must return the same order as dfs from Question 1.
// Return an empty vector if startId is invalid.
// Graph idea: the stack takes the place of the recursive calls.
//   Push startId. While the stack is not empty, pop an ID.
//   If it is already in order, skip it. Otherwise add it to order and push
//   its friends that are not in order yet. The stack is last in, first out,
//   so push the friends in REVERSE order: then the first friend is popped first.
vector<int> Graph::dfsStack(int startId) const {
	vector<int> order;
    if (getStudent(startId) == nullptr) return order;
    std::stack<int> s;
    s.push(startId);

    while(!s.empty())
    {
    	int w = s.top();
     	s.pop();
     	int index = indexOf(w);
 	   	if (contains(order, w)) // order icinde var mi
      		continue;
      	order.push_back(w);
 		std::vector<int> friend_list;
 		friend_list = STUDENTS[index].second.getFriends();
   		for (int i = (int)friend_list.size() - 1; i >= 0; i--)
     	{
    if(!contains(order, friend_list[i]))
	s.push(friend_list[i]);
   }
    }

    return order;;
}

// Question 8: Return the length of the shortest chain of friends from id1 to
// id2 (the number of friendships on it). A student is at distance 0 from
// themselves. Return -1 if id2 cannot be reached or if an ID is invalid.
// Graph idea: BFS visits students level by level, so the level where it first
// meets id2 is the distance. Keep the distance next to each ID in the queue:
// queue<pair<int, int> >, where first is the ID and second is its distance.
// int Graph::distance(int id1, int id2) const {
//     int count = 0;
//     if(id1 == id2)
//     	return count;
//     queue<pair<int, int> > q;      // first: ID, second: mesafe
//    	std::vector<int> visited;
//     q.push(make_pair(id1, 0));
//     visited.push_back(id1);
//     while(!q.empty())
//     {
//     	int id = q.front().first;
//      	int d = q.front().second;
//       	q.pop();
//      	if(id == id2)
//       		return d;
// 	    for (int f : getStudent(id)->getFriends())
//     	{
//         	if(!contains(visited, f))
// 	         {
// 		         visited.push_back(f);
// 				 q.push(make_pair(f, d+1));
// 	         }
//         }
//      	return -1;
// }
//
int Graph::distance(int id1, int id2) const {
    // TODO
    return -2;
}

// Question 9: Return the ID of the best friend suggestion for the student:
// the suggested student (Question 5) who has the most mutual friends
// (Question 3) with them. If several have the same, highest number, return
// the one that comes first in the suggestion list.
// Return -1 if there are no suggestions or if the ID is invalid.
// Graph idea: the more common neighbors two vertices have, the more likely
// they know each other.
int Graph::bestSuggestion(int id) const {
    // TODO
    return -2;
}

// Question 10: Return the number of triangles the student is in. A triangle
// is three students who are all friends with each other. Return -1 if the ID
// is invalid.
// Graph idea: the student is in a triangle with two of their friends when
// those two friends are also friends with each other. Be careful: count every
// pair of friends only once (Burak-Can and Can-Burak are the same triangle).
int Graph::countTriangles(int id) const {
    int count = 0;
    if(getStudent(id) == nullptr)
    	return -1;
    std::vector<int> friend_list =  getStudent(id)->getFriends();
    for(size_t i = 0; i  < friend_list.size(); i++)
    {
        std::vector<int> friend_list2 = getStudent(friend_list[i])->getFriends();
        for(size_t j = 0; j < friend_list2.size(); j++)
        {
            if(getStudent(friend_list2[j])->isFriend(id))
            	count++;
        }
    }
    return count/2;
}

// Question 11: Return true if the list of IDs is a path: every two students
// next to each other in the list are friends. An empty list is not a path.
// A list with one valid ID is a path. Return false if any ID is invalid.
// Graph idea: a path is a sequence of vertices where every two neighbors in
// the sequence are connected by an edge.
bool Graph::isPath(const vector<int>& path) const {

 	for(size_t i = 0; i < path.size(); i++)
    {
    	if(getStudent(path[i]) == nullptr)
     		return false;
    }
    if(path.size() == 1)
    	return true;
    if(path.empty())
    	return false;

    for(size_t i = 0; i < path.size() - 1; i++)
    {
   		//std::vector<int> friend_list = getStudent(path[i])->getFriends();
     	size_t j = i + 1;
     	if(!getStudent(path[i])->isFriend(path[j]))
			return false;

    }
    return true;
}
