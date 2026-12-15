#include "Network.h"

#include <algorithm>
#include <iostream>

using namespace std;

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE]();
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people_[i];
    }

    delete[] people_;
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   X If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   X For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   X For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   X If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   X Any other line: print exactly:
//       Error: unknown line: <line>
//   X Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    ifstream in(fileName);
    string line;
    string keyword;
    string rest;

    string name;
    string bio;
    string friend1;
    string friend2;

    if (!in.is_open()) {
        cout << "Error: could not open file " << fileName << endl;
        return false;
    }

    while (nextLine(in, line)) {
        splitFirst(line, keyword, rest);
        if (keyword == "PERSON") {
            splitFirst(rest, name, bio);
            if (indexOf(name) != -1) {
                cout << "Error: "<< name <<" is listed twice." << endl;
                return false;
            }
                int v = graph_.addVertex();
                people_[v] = new Person(name, bio);
                index_[name] = v;
        }

        else if (keyword == "FRIENDS") {
            splitFirst(rest, friend1, friend2);
            int f1 = indexOf(friend1);
            int f2 = indexOf(friend2);

            if (f1 == -1) {
                cout << "Error: "<< friend1 <<" is not in the network." << endl;
                return false;
            }
            if (f2 == -1) {
                cout << "Error: "<< friend2 <<" is not in the network." << endl;
                return false;
            }
            if (!graph_.addEdge(f1, f2)) {
                cout << "Error: bad friendship " << friend1 << " " << friend2 << "." << endl;
                return false;
            }
        }

        else {
            cout << "Error: unknown line: " << line << endl;
            return false;
        }
    }

    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    for (int v = 0; v < graph_.numVertices(); v++) {
        dist[v] = -1;
        parent[v] = -1;
    }

        dist[start] = 0;

        Queue<int> q;
        q.enqueue(new int(start));

        while (!q.isEmpty()) {
            int* pointer = q.dequeue();
            int current = *pointer;
            delete pointer;

            Node<int>* cur = graph_.neighbors(current);
            while (cur != nullptr) {
                int n = *((cur->data));
                cur = cur->next;

                if (dist[n] == -1) {
                    dist[n] = dist[current] + 1;
                    parent[n] = current;
                    q.enqueue(new int(n));
                }
            }

        }

    }

// TODO 10: print how a and b are connected.
//   X If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   X If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int aIndexOf = indexOf(a);
    int bIndexOf = indexOf(b);

    if (aIndexOf == -1) {
        cout << "Error: "<< a <<" is not in the network." << endl;
        return;
    }
    if (bIndexOf == -1) {
        cout << "Error: "<< b <<" is not in the network." << endl;
        return;
    }
    if (a == b) {
        cout << "That is the same person." << endl;
        return;
    }

    int n = graph_.numVertices();
    int* parent = new int[n];
    int* dist = new int[n];
    bfs(aIndexOf, parent, dist);
    if (dist[bIndexOf] == -1) {
        cout << a << " and " << b << " are not connected." << endl;
        delete[] parent;
        delete[] dist;
        return;
    }

    int* path = new int[dist[bIndexOf] + 1];

    cout << "Degrees of separation: " << dist[bIndexOf] << endl;

    int d = dist[bIndexOf];
    int v = bIndexOf;

    for (int i = d; i >= 0; i--) {
        path[i] = v;
        v = parent[v];
    }

    cout << "Path: ";
    for (int i = 0; i <= d; i++) {
        cout << people_[path[i]]->getName();
        if (i < d) {cout << " -> ";}
    }
    cout << endl;

    delete[] path;
    delete[] parent;
    delete[] dist;
}

// TODO 11: suggest new friends for name: friends of friends who are not
//  already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int personIndex = indexOf(name);
    if (personIndex == -1) {
        cout << "Error: "<< name <<" is not in the network." << endl;
        return;
    }

    int numPeople = graph_.numVertices();
    int* mutualCount = new int[numPeople]();

    Node<int>* friendNode = graph_.neighbors(personIndex);
    while (friendNode != nullptr) {
        int friendIndex = *(friendNode->data);

        Node<int>* fofNode = graph_.neighbors(friendIndex);
        while (fofNode != nullptr) {
            int candidateIndex = *(fofNode->data);
            mutualCount[candidateIndex]++;
            fofNode = fofNode->next;
        }

        friendNode = friendNode->next;
    }

    cout << "Friend suggestions for " << name << ":" << endl;
    int suggestionCount = 0;
    for (int candidateIndex = 0; candidateIndex < numPeople; candidateIndex++) {
        if (candidateIndex == personIndex) continue;
        if (graph_.hasEdge(personIndex, candidateIndex)) continue;
        if (mutualCount[candidateIndex] > 0) {
            cout << "  " << people_[candidateIndex]->getName()
                 << " (" << mutualCount[candidateIndex] << " mutual)" << endl;
            suggestionCount++;
        }
    }
    if (suggestionCount == 0) {
        cout << "  (none)" << endl;
    }

    delete[] mutualCount;
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;

    Node<int>* friendNode = graph_.neighbors(v);
    while (friendNode != nullptr) {
        int friendIndex = *(friendNode->data);

        if (group[friendIndex] == 0) {
            markGroup(friendIndex, group, groupNumber);
        }

        friendNode = friendNode->next;
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int numPeople = graph_.numVertices();
    int* group = new int[numPeople]();
    int groupCount = 0;

    for (int i = 0; i < numPeople; i++) {
        if (group[i] == 0) {
            groupCount++;
            markGroup(i, group, groupCount);
        }
    }

    cout << "Friend groups: " << groupCount << endl;

    for (int groupNumber = 1; groupNumber <= groupCount; groupNumber++) {
        int groupSize = 0;

        for (int i = 0; i < numPeople; i++) {
            if (group[i] == groupNumber) {
                groupSize++;
            }
        }

        cout << "Group " << groupNumber << " (" << groupSize << "): ";

        bool firstName = true;
        for (int i = 0; i < numPeople; i++) {
            if (group[i] != groupNumber) {continue;}
            if (!firstName) {cout << ", ";}

            cout << people_[i]->getName();
            firstName = false;
        }

        cout << endl;
    }

    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
// ===== Example Output =====
// Names: 17
// Buckets: 29
// Load factor: 0.586207
// Bucket 2: ## Dani Ivan
// Bucket 5: ## Ben Eli
// Bucket 6: # Gus
// ...
// Bucket 16: ### Fatima Jade Nia
// ...
// Longest chain: 3


void Network::hashReport() const {
    cout << "Names: " << index_.size() << endl;
    cout << "Buckets: " << index_.bucket_count() << endl;
    cout << "Load factor: " << index_.load_factor() << endl;

    int longestChain = 0;
    int numPeople = graph_.numVertices();

    for (int bucketNum = 0; bucketNum < index_.bucket_count(); bucketNum++) {
        int chain = index_.bucket_size(bucketNum);

        // buckets
        if (chain == 0) {continue;}
        if (chain > longestChain) {
            longestChain = chain;
        }
        cout << "Bucket " << bucketNum << ": " << string(chain, '#');

        // names
        for (int i = 0; i < numPeople; i++) {
            string name = people_[i]->getName();
            if (index_.bucket(name) == bucketNum) {
                cout << " " << name;
            }
        }
        cout << endl;

    }

    cout << "Longest chain: " << longestChain << endl;
}
