#include "Graph.h"
#include <iostream>
#include <queue>
#include <stack>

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
    if (getStudent(startId) == nullptr) {
        return order;
    }
    queue<int> q;
    order.push_back(startId);
    q.push(startId);
    while (!q.empty()) {
        int id = q.front();
        q.pop();
        for (int f : getStudent(id)->getFriends()) {
            if (!contains(order, f)) {   // not visited yet
                order.push_back(f);
                q.push(f);
            }
        }
    }
    return order;
}

// Question 1: DFS goes as deep as possible through the first unvisited
// friend before coming back to try the next one.
vector<int> Graph::dfs(int startId) const {
    vector<int> order;
    if (getStudent(startId) == nullptr) {
        return order;
    }
    dfsVisit(startId, order);
    return order;
}

void Graph::dfsVisit(int id, vector<int>& order) const {
    order.push_back(id);
    for (int f : getStudent(id)->getFriends()) {
        if (!contains(order, f)) {       // not visited yet
            dfsVisit(f, order);          // go deeper first
        }
    }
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
    if (getStudent(id1) == nullptr || getStudent(id2) == nullptr) {
        return false;
    }
    return contains(bfs(id1), id2);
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
    if (getStudent(startId) == nullptr) {
        return order;
    }
    stack<int> s;
    s.push(startId);
    while (!s.empty()) {
        int id = s.top();
        s.pop();
        if (contains(order, id)) {
            continue;
        }
        order.push_back(id);
        const vector<int>& friends = getStudent(id)->getFriends();
        for (int k = (int)friends.size() - 1; k >= 0; k--) {
            if (!contains(order, friends[k])) {
                s.push(friends[k]);
            }
        }
    }
    return order;
}

// Question 8: Return the length of the shortest chain of friends from id1 to
// id2 (the number of friendships on it). A student is at distance 0 from
// themselves. Return -1 if id2 cannot be reached or if an ID is invalid.
// Graph idea: BFS visits students level by level, so the level where it first
// meets id2 is the distance. Keep the distance next to each ID in the queue:
// queue<pair<int, int> >, where first is the ID and second is its distance.
int Graph::distance(int id1, int id2) const {
    if (getStudent(id1) == nullptr || getStudent(id2) == nullptr) {
        return -1;
    }
    vector<int> visited;
    queue<pair<int, int> > q;
    visited.push_back(id1);
    q.push(make_pair(id1, 0));
    while (!q.empty()) {
        int id = q.front().first;
        int d = q.front().second;
        q.pop();
        if (id == id2) {
            return d;
        }
        for (int f : getStudent(id)->getFriends()) {
            if (!contains(visited, f)) {
                visited.push_back(f);
                q.push(make_pair(f, d + 1));
            }
        }
    }
    return -1;
}

// Question 9: Return the ID of the best friend suggestion for the student:
// the suggested student (Question 5) who has the most mutual friends
// (Question 3) with them. If several have the same, highest number, return
// the one that comes first in the suggestion list.
// Return -1 if there are no suggestions or if the ID is invalid.
// Graph idea: the more common neighbors two vertices have, the more likely
// they know each other.
int Graph::bestSuggestion(int id) const {
    vector<int> suggestions = suggestFriends(id);
    int best = -1;
    int bestCount = -1;
    for (int candidate : suggestions) {
        int count = mutualFriends(id, candidate).size();
        if (count > bestCount) {
            bestCount = count;
            best = candidate;
        }
    }
    return best;
}

// Question 10: Return the number of triangles the student is in. A triangle
// is three students who are all friends with each other. Return -1 if the ID
// is invalid.
// Graph idea: go through every pair of the student's friends once, with two
// positions i < j in the friend list, and check if those two are friends.
int Graph::countTriangles(int id) const {
    const Student* s = getStudent(id);
    if (s == nullptr) {
        return -1;
    }
    const vector<int>& friends = s->getFriends();
    int count = 0;
    for (size_t i = 0; i < friends.size(); i++) {
        for (size_t j = i + 1; j < friends.size(); j++) {
            if (getStudent(friends[i])->isFriend(friends[j])) {
                count++;
            }
        }
    }
    return count;
}

// Question 11: Return true if the list of IDs is a path: every two students
// next to each other in the list are friends. An empty list is not a path.
// A list with one valid ID is a path. Return false if any ID is invalid.
bool Graph::isPath(const vector<int>& path) const {
    if (path.empty()) {
        return false;
    }
    for (size_t i = 0; i < path.size(); i++) {
        if (getStudent(path[i]) == nullptr) {
            return false;                // invalid ID
        }
    }
    for (size_t i = 0; i + 1 < path.size(); i++) {
        if (!getStudent(path[i])->isFriend(path[i + 1])) {
            return false;                // these two are not friends
        }
    }
    return true;
}
