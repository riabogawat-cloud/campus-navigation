#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <iomanip>

using namespace std;

class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adjacencyList;
    
    // Helper to validate node existence
    bool nodeExists(const string& node) const {
        return adjacencyList.find(node) != adjacencyList.end();
    }
    
    // Trim whitespace from string
    string trim(const string& str) const {
        size_t first = str.find_first_not_of(' ');
        if (first == string::npos) return "";
        size_t last = str.find_last_not_of(' ');
        return str.substr(first, (last - first + 1));
    }

public:
    // Modified addEdge with validation
    bool addEdge(const string& u, const string& v, int weight) {
        if (weight <= 0) {
            cerr << "Error: Edge weight must be positive. Got: " << weight << endl;
            return false;
        }
        
        string u_trimmed = trim(u);
        string v_trimmed = trim(v);
        
        if (u_trimmed.empty() || v_trimmed.empty()) {
            cerr << "Error: Node names cannot be empty or just whitespace." << endl;
            return false;
        }
        
        adjacencyList[u_trimmed].push_back({v_trimmed, weight});
        adjacencyList[v_trimmed].push_back({u_trimmed, weight}); // Undirected graph
        
        return true;
    }
    
    // Clear the entire graph
    void clear() {
        adjacencyList.clear();
    }
    
    // Check if graph is empty
    bool isEmpty() const {
        return adjacencyList.empty();
    }
    
    // Get number of nodes
    int getNodeCount() const {
        return adjacencyList.size();
    }
    
    // Get number of edges
    int getEdgeCount() const {
        int count = 0;
        for (const auto& node : adjacencyList) {
            count += node.second.size();
        }
        return count / 2; // Undirected graph, each edge counted twice
    }
    
    // Get all nodes for display/validation
    vector<string> getAllNodes() const {
        vector<string> nodes;
        for (const auto& pair : adjacencyList) {
            nodes.push_back(pair.first);
        }
        return nodes;
    }
    
    // Display the graph structure
    void printGraph() const {
        if (isEmpty()) {
            cout << "\n⚠️  Graph is empty. Add some edges first." << endl;
            return;
        }
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     GRAPH STRUCTURE                          " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        cout << left << setw(25) << "📍 NODE" << "CONNECTIONS" << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        vector<string> nodes = getAllNodes();
        sort(nodes.begin(), nodes.end());
        
        for (const auto& node : nodes) {
            cout << left << setw(25) << ("  " + node);
            
            const auto& neighbors = adjacencyList.at(node);
            if (neighbors.empty()) {
                cout << "⚠️  Isolated (no connections)";
            } else {
                for (size_t i = 0; i < neighbors.size(); i++) {
                    if (i > 0) cout << ", ";
                    cout << neighbors[i].first << "(" << neighbors[i].second << ")";
                }
            }
            cout << endl;
        }
        
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        cout << "📊 Statistics: " << getNodeCount() << " nodes, " 
             << getEdgeCount() << " edges" << endl;
    }
    
    // Enhanced Dijkstra with proper error handling
    pair<vector<string>, int> dijkstra(const string& start, const string& end) {
        vector<string> path;
        int totalDistance = -1;
        
        if (isEmpty()) {
            cerr << "Error: Graph is empty! Add some edges first." << endl;
            return {path, totalDistance};
        }
        
        // Input validation
        string start_trimmed = trim(start);
        string end_trimmed = trim(end);
        
        if (!nodeExists(start_trimmed)) {
            cerr << "Error: Start node '" << start << "' not found in graph!" << endl;
            return {path, totalDistance};
        }
        
        if (!nodeExists(end_trimmed)) {
            cerr << "Error: End node '" << end << "' not found in graph!" << endl;
            return {path, totalDistance};
        }
        
        if (start_trimmed == end_trimmed) {
            cout << "Start and end nodes are the same." << endl;
            return {{start_trimmed}, 0};
        }
        
        // Initialize distance and parent maps
        unordered_map<string, int> distance;
        unordered_map<string, string> parent;
        
        for (const auto& node : adjacencyList) {
            distance[node.first] = INT_MAX;
        }
        
        // Priority queue: (distance, node)
        priority_queue<pair<int, string>,
                      vector<pair<int, string>>,
                      greater<pair<int, string>>> minHeap;
        
        distance[start_trimmed] = 0;
        parent[start_trimmed] = "";
        minHeap.push({0, start_trimmed});
        
        // Dijkstra's algorithm
        while (!minHeap.empty()) {
            auto [currentDist, currentNode] = minHeap.top();
            minHeap.pop();
            
            // Skip if we found a better path already
            if (currentDist > distance[currentNode]) {
                continue;
            }
            
            // Early exit if we reached destination
            if (currentNode == end_trimmed) {
                break;
            }
            
            // Explore neighbors
            for (const auto& neighbor : adjacencyList.at(currentNode)) {
                string nextNode = neighbor.first;
                int edgeWeight = neighbor.second;
                int newDist = currentDist + edgeWeight;
                
                if (newDist < distance[nextNode]) {
                    distance[nextNode] = newDist;
                    parent[nextNode] = currentNode;
                    minHeap.push({newDist, nextNode});
                }
            }
        }
        
        // Reconstruct path if destination is reachable
        if (distance[end_trimmed] == INT_MAX) {
            cout << "No path exists from " << start << " to " << end << endl;
            return {path, totalDistance};
        }
        
        // Build path from end to start
        string currentNode = end_trimmed;
        while (currentNode != "") {
            path.push_back(currentNode);
            currentNode = parent[currentNode];
        }
        
        reverse(path.begin(), path.end());
        totalDistance = distance[end_trimmed];
        
        return {path, totalDistance};
    }
    
    // Display path in a user-friendly format
    void displayPath(const vector<string>& path, int distance) const {
        if (path.empty()) {
            cout << "No path to display." << endl;
            return;
        }
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     SHORTEST PATH FOUND                       " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        // ASCII art path visualization
        cout << "    🚩 START: " << path[0] << endl;
        
        for (size_t i = 1; i < path.size(); i++) {
            cout << "        │" << endl;
            cout << "        ▼" << endl;
            if (i == path.size() - 1) {
                cout << "    🏁 END: " << path[i] << endl;
            } else {
                cout << "    📍 " << path[i] << endl;
            }
        }
        
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        cout << "📊 PATH SUMMARY:" << endl;
        cout << "   • Total Distance: " << distance << " units" << endl;
        cout << "   • Number of Stops: " << path.size() - 1 << endl;
        cout << "   • Route: ";
        
        // Compact path representation
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " → ";
        }
        cout << endl;
    }
    
    // Find nodes within certain distance
    vector<string> findNodesWithinDistance(const string& start, int maxDistance) {
        vector<string> reachableNodes;
        
        if (isEmpty()) {
            cerr << "Error: Graph is empty!" << endl;
            return reachableNodes;
        }
        
        string start_trimmed = trim(start);
        if (!nodeExists(start_trimmed)) {
            cerr << "Error: Start node not found!" << endl;
            return reachableNodes;
        }
        
        if (maxDistance <= 0) {
            cout << "Maximum distance must be positive." << endl;
            return reachableNodes;
        }
        
        unordered_map<string, int> distance;
        for (const auto& node : adjacencyList) {
            distance[node.first] = INT_MAX;
        }
        
        priority_queue<pair<int, string>,
                      vector<pair<int, string>>,
                      greater<pair<int, string>>> minHeap;
        
        distance[start_trimmed] = 0;
        minHeap.push({0, start_trimmed});
        
        while (!minHeap.empty()) {
            auto [currentDist, currentNode] = minHeap.top();
            minHeap.pop();
            
            if (currentDist > distance[currentNode]) continue;
            
            if (currentDist <= maxDistance && currentNode != start_trimmed) {
                reachableNodes.push_back(currentNode);
            }
            
            for (const auto& neighbor : adjacencyList.at(currentNode)) {
                string nextNode = neighbor.first;
                int edgeWeight = neighbor.second;
                int newDist = currentDist + edgeWeight;
                
                if (newDist < distance[nextNode] && newDist <= maxDistance) {
                    distance[nextNode] = newDist;
                    minHeap.push({newDist, nextNode});
                }
            }
        }
        
        sort(reachableNodes.begin(), reachableNodes.end());
        return reachableNodes;
    }
    
    // Load graph from user input string
    bool loadFromString(const string& input) {
        clear();
        stringstream ss(input);
        string line;
        int edgeCount = 0;
        
        cout << "\n📝 Parsing your map input..." << endl;
        
        while (getline(ss, line, ';')) {
            line = trim(line);
            if (line.empty()) continue;
            
            stringstream edgeStream(line);
            string u, v;
            int weight;
            
            if (edgeStream >> u >> v >> weight) {
                if (addEdge(u, v, weight)) {
                    edgeCount++;
                }
            } else {
                cout << "⚠️  Skipping invalid line: " << line << endl;
            }
        }
        
        if (edgeCount > 0) {
            cout << "✅ Successfully loaded " << edgeCount 
                 << " edges with " << getNodeCount() << " nodes." << endl;
            return true;
        } else {
            cout << "❌ No valid edges found in input." << endl;
            return false;
        }
    }
    
    // Export graph to string format
    string exportToString() const {
        if (isEmpty()) return "";
        
        stringstream ss;
        unordered_map<string, unordered_map<string, bool>> exportedEdges;
        
        for (const auto& node : adjacencyList) {
            string u = node.first;
            for (const auto& neighbor : node.second) {
                string v = neighbor.first;
                int weight = neighbor.second;
                
                // Avoid duplicate edges (undirected graph)
                if (!exportedEdges[u][v] && !exportedEdges[v][u]) {
                    ss << u << " " << v << " " << weight << ";\n";
                    exportedEdges[u][v] = true;
                }
            }
        }
        
        return ss.str();
    }
};

class CampusNavigationSystem {
private:
    Graph campusMap;
    bool isCustomMap = false;
    
    void displayWelcome() {
        cout << "\n";
        cout << "╔══════════════════════════════════════════════════════════════╗" << endl;
        cout << "║              🎓 CAMPUS NAVIGATION SYSTEM 🎓                 ║" << endl;
        cout << "║                    with Custom Map Input                     ║" << endl;
        cout << "╚══════════════════════════════════════════════════════════════╝" << endl;
        cout << "\nWelcome! You can either use our predefined campus map or create" << endl;
        cout << "your own custom map with any locations you want!" << endl;
    }
    
    void initializePredefinedMap() {
        campusMap.clear();
        isCustomMap = false;
        
        cout << "\n🗺️  Loading Predefined Campus Map..." << endl;
        
        // Core academic buildings
        campusMap.addEdge("Hostel", "Main Gate", 5);
        campusMap.addEdge("Main Gate", "Admin Block", 3);
        campusMap.addEdge("Admin Block", "Library", 4);
        campusMap.addEdge("Library", "Computer Lab", 2);
        campusMap.addEdge("Computer Lab", "ECE Department", 3);
        campusMap.addEdge("ECE Department", "Cafeteria", 4);
        
        // Additional connections
        campusMap.addEdge("Hostel", "Cafeteria", 7);
        campusMap.addEdge("Main Gate", "Library", 6);
        campusMap.addEdge("Admin Block", "Cafeteria", 5);
        campusMap.addEdge("Library", "Sports Complex", 8);
        campusMap.addEdge("Cafeteria", "Sports Complex", 3);
        campusMap.addEdge("Sports Complex", "Auditorium", 2);
        campusMap.addEdge("Auditorium", "Parking Lot", 4);
        campusMap.addEdge("Parking Lot", "Main Gate", 2);
        
        cout << "✅ Predefined map loaded with " 
             << campusMap.getNodeCount() << " locations." << endl;
    }
    
    void createCustomMap() {
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                    CREATE CUSTOM MAP                           " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        cout << "\nYou can create your own map! Here are your options:" << endl;
        cout << "\n1️⃣  Interactive Mode (Enter edges one by one)" << endl;
        cout << "2️⃣  Bulk Input Mode (Enter all edges at once)" << endl;
        cout << "3️⃣  Load Sample Map (City, Office, etc.)" << endl;
        cout << "0️⃣  Go Back" << endl;
        
        cout << "\nChoose input method (0-3): ";
        string choice;
        getline(cin, choice);
        
        if (choice == "0") return;
        
        campusMap.clear();
        isCustomMap = true;
        
        if (choice == "1") {
            interactiveMapInput();
        } else if (choice == "2") {
            bulkMapInput();
        } else if (choice == "3") {
            loadSampleMap();
        } else {
            cout << "Invalid choice. Returning to menu." << endl;
        }
    }
    
    void interactiveMapInput() {
        cout << "\n───────────────────────────────────────────────────────────────" << endl;
        cout << "               INTERACTIVE MAP CREATION                         " << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        cout << "\nEnter edges one by one. Type 'done' when finished." << endl;
        cout << "Format: <Location1> <Location2> <Distance>" << endl;
        cout << "Example: Home Office 5" << endl;
        
        int edgeCount = 0;
        while (true) {
            cout << "\nEdge " << edgeCount + 1 << " (or 'done'): ";
            string input;
            getline(cin, input);
            
            if (input == "done" || input == "DONE") break;
            
            stringstream ss(input);
            string u, v;
            int weight;
            
            if (ss >> u >> v >> weight) {
                if (campusMap.addEdge(u, v, weight)) {
                    edgeCount++;
                    cout << "   ✅ Added: " << u << " ←" << weight << "→ " << v << endl;
                }
            } else {
                cout << "   ❌ Invalid format. Use: Location1 Location2 Distance" << endl;
                cout << "   💡 Example: Home Supermarket 3" << endl;
            }
        }
        
        cout << "\n✅ Custom map created with " << edgeCount 
             << " edges and " << campusMap.getNodeCount() << " locations." << endl;
    }
    
    void bulkMapInput() {
        cout << "\n───────────────────────────────────────────────────────────────" << endl;
        cout << "                 BULK MAP INPUT                                 " << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        cout << "\n📝 Enter all edges at once, separated by semicolons (;)" << endl;
        cout << "Format: Location1 Location2 Distance; Location3 Location4 Distance; ..." << endl;
        cout << "\nExample Input:" << endl;
        cout << "Home Office 5; Office Gym 2; Home Mall 8; Mall Cinema 3" << endl;
        cout << "\nEnter your map edges:\n> ";
        
        string input;
        getline(cin, input);
        
        if (campusMap.loadFromString(input)) {
            cout << "\n✅ Bulk input successful!" << endl;
        }
    }
    
    void loadSampleMap() {
        cout << "\n───────────────────────────────────────────────────────────────" << endl;
        cout << "                 CHOOSE SAMPLE MAP                              " << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        cout << "\n1️⃣  City Map (Places in a city)" << endl;
        cout << "2️⃣  Office Map (Office building layout)" << endl;
        cout << "3️⃣  University Map (Different campus)" << endl;
        cout << "4️⃣  Transportation Map (Bus/Train stations)" << endl;
        
        cout << "\nChoose sample map (1-4): ";
        string choice;
        getline(cin, choice);
        
        campusMap.clear();
        
        if (choice == "1") {
            // City Map
            campusMap.addEdge("Home", "Supermarket", 3);
            campusMap.addEdge("Home", "Park", 2);
            campusMap.addEdge("Supermarket", "Mall", 4);
            campusMap.addEdge("Mall", "Cinema", 1);
            campusMap.addEdge("Park", "Gym", 3);
            campusMap.addEdge("Gym", "Cinema", 2);
            campusMap.addEdge("Supermarket", "Bank", 5);
            cout << "✅ City Map loaded (7 locations)" << endl;
            
        } else if (choice == "2") {
            // Office Map
            campusMap.addEdge("Reception", "IT Dept", 2);
            campusMap.addEdge("Reception", "HR Dept", 1);
            campusMap.addEdge("IT Dept", "Server Room", 1);
            campusMap.addEdge("HR Dept", "Conference Room", 2);
            campusMap.addEdge("Conference Room", "Cafeteria", 3);
            campusMap.addEdge("Cafeteria", "IT Dept", 4);
            campusMap.addEdge("Server Room", "Manager Office", 3);
            cout << "✅ Office Map loaded (7 locations)" << endl;
            
        } else if (choice == "3") {
            // University Map
            campusMap.addEdge("Dorm A", "Science Building", 5);
            campusMap.addEdge("Dorm B", "Library", 4);
            campusMap.addEdge("Library", "Science Building", 2);
            campusMap.addEdge("Science Building", "Cafeteria", 3);
            campusMap.addEdge("Cafeteria", "Sports Center", 6);
            campusMap.addEdge("Library", "Arts Building", 4);
            campusMap.addEdge("Arts Building", "Auditorium", 2);
            cout << "✅ University Map loaded (8 locations)" << endl;
            
        } else if (choice == "4") {
            // Transportation Map
            campusMap.addEdge("Station A", "Station B", 4);
            campusMap.addEdge("Station B", "Station C", 3);
            campusMap.addEdge("Station C", "Station D", 5);
            campusMap.addEdge("Station A", "Station D", 10);
            campusMap.addEdge("Station B", "Bus Terminal", 2);
            campusMap.addEdge("Bus Terminal", "Airport", 8);
            campusMap.addEdge("Station D", "Airport", 6);
            cout << "✅ Transportation Map loaded (6 locations)" << endl;
            
        } else {
            cout << "Invalid choice. Loading default city map." << endl;
            loadSampleMap(); // Recursive call with default
            return;
        }
        
        isCustomMap = true;
    }
    
    void exportCurrentMap() {
        if (campusMap.isEmpty()) {
            cout << "\n⚠️  No map to export. Create or load a map first." << endl;
            return;
        }
        
        string mapData = campusMap.exportToString();
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                    EXPORT MAP DATA                            " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        cout << "\n📋 Copy the text below to save your map:" << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        cout << mapData;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        cout << "\n💡 You can paste this later in Bulk Input Mode to reload the map." << endl;
    }
    
    void findAndDisplayPath() {
        if (campusMap.isEmpty()) {
            cout << "\n⚠️  No map loaded! Please create or load a map first." << endl;
            return;
        }
        
        string start, end;
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     FIND SHORTEST PATH                        " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        cout << "\n📋 Available locations:" << endl;
        vector<string> nodes = campusMap.getAllNodes();
        sort(nodes.begin(), nodes.end());
        
        // Display nodes in columns
        for (size_t i = 0; i < nodes.size(); i++) {
            cout << "   • " << left << setw(20) << nodes[i];
            if ((i + 1) % 3 == 0) cout << endl;
        }
        if (nodes.size() % 3 != 0) cout << endl;
        
        cout << "\nEnter starting location: ";
        getline(cin, start);
        
        cout << "Enter destination: ";
        getline(cin, end);
        
        cout << "\n⚡ Calculating shortest path..." << endl;
        
        auto [path, distance] = campusMap.dijkstra(start, end);
        
        if (!path.empty()) {
            campusMap.displayPath(path, distance);
        }
    }
    
    void showAllLocations() {
        if (campusMap.isEmpty()) {
            cout << "\n⚠️  No map loaded! Please create or load a map first." << endl;
            return;
        }
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     ALL LOCATIONS                             " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        vector<string> nodes = campusMap.getAllNodes();
        sort(nodes.begin(), nodes.end());
        
        cout << "\n📍 Total Locations: " << nodes.size() << endl;
        cout << "───────────────────────────────────────────────────────────────" << endl;
        
        int count = 0;
        for (const auto& node : nodes) {
            cout << "   " << left << setw(25) << ("📍 " + node);
            count++;
            
            if (count % 3 == 0) cout << endl;
        }
        if (count % 3 != 0) cout << endl;
        
        cout << "───────────────────────────────────────────────────────────────" << endl;
    }
    
    void showGraphStructure() {
        campusMap.printGraph();
    }
    
    void addNewConnection() {
        if (campusMap.isEmpty() && !isCustomMap) {
            cout << "\n⚠️  Please create a custom map first to add connections." << endl;
            cout << "   Use option 2 from the main menu." << endl;
            return;
        }
        
        string node1, node2;
        int weight;
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                   ADD NEW CONNECTION                          " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        cout << "\nEnter first location: ";
        getline(cin, node1);
        
        cout << "Enter second location: ";
        getline(cin, node2);
        
        cout << "Enter distance between them: ";
        cin >> weight;
        cin.ignore();  // Clear newline
        
        if (campusMap.addEdge(node1, node2, weight)) {
            cout << "\n✅ Connection added successfully!" << endl;
            cout << "   " << node1 << " ←" << weight << "→ " << node2 << endl;
            
            if (!isCustomMap) {
                cout << "\n💡 Note: You've modified the predefined map. " << endl;
                cout << "   Consider creating a custom map for your changes." << endl;
            }
        }
    }
    
    void findNearbyPlaces() {
        if (campusMap.isEmpty()) {
            cout << "\n⚠️  No map loaded! Please create or load a map first." << endl;
            return;
        }
        
        string start;
        int maxDistance;
        
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     FIND NEARBY PLACES                        " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        cout << "\nEnter your current location: ";
        getline(cin, start);
        
        cout << "Enter maximum distance you're willing to travel: ";
        cin >> maxDistance;
        cin.ignore();
        
        if (maxDistance <= 0) {
            cout << "⚠️  Distance must be positive!" << endl;
            return;
        }
        
        vector<string> nearby = campusMap.findNodesWithinDistance(start, maxDistance);
        
        if (nearby.empty()) {
            cout << "\n😔 No places found within " << maxDistance << " units." << endl;
            cout << "   Try increasing the distance or check your location." << endl;
        } else {
            cout << "\n🎯 Places reachable within " << maxDistance << " units:" << endl;
            cout << "───────────────────────────────────────────────────────────────" << endl;
            for (const auto& place : nearby) {
                cout << "   • " << place << endl;
            }
            cout << "───────────────────────────────────────────────────────────────" << endl;
            cout << "Total: " << nearby.size() << " locations" << endl;
        }
    }
    
    void displayCurrentMapInfo() {
        cout << "\n═══════════════════════════════════════════════════════════════" << endl;
        cout << "                     CURRENT MAP INFO                          " << endl;
        cout << "═══════════════════════════════════════════════════════════════" << endl;
        
        if (campusMap.isEmpty()) {
            cout << "\n⚠️  No map currently loaded." << endl;
        } else {
            cout << "\n📊 Map Statistics:" << endl;
            cout << "   • Number of Locations: " << campusMap.getNodeCount() << endl;
            cout << "   • Number of Paths/Connections: " << campusMap.getEdgeCount() << endl;
            cout << "   • Map Type: " << (isCustomMap ? "Custom Map" : "Predefined Campus Map") << endl;
            
            if (isCustomMap) {
                cout << "   💡 This is your custom map. Export it to save for later!" << endl;
            }
        }
    }

public:
    void run() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
        
        displayWelcome();
        
        // Always start with predefined map
        initializePredefinedMap();
        
        while (true) {
            cout << "\n═══════════════════════════════════════════════════════════════" << endl;
            cout << "                         MAIN MENU                              " << endl;
            cout << "═══════════════════════════════════════════════════════════════" << endl;
            
            cout << "\n🗺️  MAP OPTIONS:" << endl;
            cout << "   1️⃣  Use Predefined Campus Map" << endl;
            cout << "   2️⃣  Create Custom Map (Your own locations)" << endl;
            cout << "   3️⃣  Export Current Map Data" << endl;
            
            cout << "\n📍 NAVIGATION OPTIONS:" << endl;
            cout << "   4️⃣  Find Shortest Path" << endl;
            cout << "   5️⃣  View All Locations" << endl;
            cout << "   6️⃣  View Graph Structure" << endl;
            cout << "   7️⃣  Add New Connection" << endl;
            cout << "   8️⃣  Find Nearby Places" << endl;
            
            cout << "\n📊 SYSTEM OPTIONS:" << endl;
            cout << "   9️⃣  Show Current Map Info" << endl;
            cout << "   0️⃣  Exit" << endl;
            
            cout << "\n═══════════════════════════════════════════════════════════════" << endl;
            cout << "Current Map: " << (isCustomMap ? "Custom" : "Predefined Campus") 
                 << " (" << campusMap.getNodeCount() << " locations)" << endl;
            cout << "Enter your choice (0-9): ";
            
            string choice;
            getline(cin, choice);
            
            if (choice == "1") {
                initializePredefinedMap();
            } else if (choice == "2") {
                createCustomMap();
            } else if (choice == "3") {
                exportCurrentMap();
            } else if (choice == "4") {
                findAndDisplayPath();
            } else if (choice == "5") {
                showAllLocations();
            } else if (choice == "6") {
                showGraphStructure();
            } else if (choice == "7") {
                addNewConnection();
            } else if (choice == "8") {
                findNearbyPlaces();
            } else if (choice == "9") {
                displayCurrentMapInfo();
            } else if (choice == "0") {
                cout << "\n═══════════════════════════════════════════════════════════════" << endl;
                cout << "                 THANK YOU FOR USING OUR SYSTEM!               " << endl;
                cout << "                       GOODBYE! 👋                            " << endl;
                cout << "═══════════════════════════════════════════════════════════════" << endl;
                break;
            } else {
                cout << "⚠️  Invalid choice. Please enter a number between 0 and 9." << endl;
            }
            
            cout << "\nPress Enter to continue...";
            cin.get();
        }
    }
};

int main() {
    CampusNavigationSystem navigator;
    navigator.run();
    return 0;
}