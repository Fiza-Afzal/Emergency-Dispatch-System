#include <iostream>
#include <fstream>
using namespace std;


//  HELPER FUNCTIONS 
int stringLength(const char* str) {
	int len = 0;
	while (str[len] != '\0') len++;
	return len;
}

void stringCopy(char* dest, const char* src) {
	int i = 0;
	while (src[i] != '\0') {
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

bool stringCompare(const char* str1, const char* str2) {
	int i = 0;
	while (str1[i] != '\0' && str2[i] != '\0') {
		if (str1[i] != str2[i]) return false;
		i++;
	}
	return str1[i] == str2[i];
}

int stringToInt(const char* str) {
	int result = 0;
	int i = 0;
	bool negative = false;

	if (str[0] == '-') {
		negative = true;
		i = 1;
	}

	while (str[i] != '\0') {
		result = result * 10 + (str[i] - '0');
		i++;
	}

	return negative ? -result : result;
}

void intToString(int num, char* str) {
	if (num == 0) {
		str[0] = '0';
		str[1] = '\0';
		return;
	}

	int i = 0;
	bool negative = false;

	if (num < 0) {
		negative = true;
		num = -num;
	}

	while (num > 0) {
		str[i++] = (num % 10) + '0';
		num /= 10;
	}

	if (negative) str[i++] = '-';
	str[i] = '\0';

	// Reverse
	for (int j = 0; j < i / 2; j++) {
		char temp = str[j];
		str[j] = str[i - 1 - j];
		str[i - 1 - j] = temp;
	}
}


// |---------------------------------------------------------------------------------------|
// INCIDENT STRUCTURE 
struct Incident {
	int incidentID;
	int locationID;
	char type[20]; // Medical, Fire, Crime
	int urgencyLevel; // 1=High, 5=Low
	char status[20]; // Pending, Dispatched, Closed
	char timeStamp[30];

	Incident() {
		incidentID = 0;
		locationID = 0;
		urgencyLevel = 5;
		stringCopy(status, "Pending");
		stringCopy(type, "");
		stringCopy(timeStamp, "");
	}
};


// |---------------------------------------------------------------------------------------|
// VEHICLE STRUCTURE 
struct Vehicle {
	char vehicleID[20];
	char type[20]; // Ambulance, Fire Truck, Police Car
	int currentLocationID;
	char status[20]; // Available, En Route, Maintenance

	Vehicle() {
		currentLocationID = 0;
		stringCopy(status, "Available");
		stringCopy(vehicleID, "");
		stringCopy(type, "");
	}
};

// |---------------------------------------------------------------------------------------|
//   MIN-HEAP IMPLEMENTATION (Incident Priority Queue)
//   Yeh heap incidents ko urgency level ke hisaab se priority deta hai.
//   lower urgencyLevel = more urgent = top of heap.

class IncidentMinHeap {
private:
	Incident* heap;   
	int capacity;     // Max incidents
	int size;         // Current incidents

	// heapifyUp:
	// Jab naya incident add hota hai, wo end me lagta hai.
	// Ab usko upar bubble karwana hota hai agar uski urgency zyada ho.
	// Min-heap me chhota number upar jata hai
	void heapifyUp(int index) {
		while (index > 0) {
			int parent = (index - 1) / 2;

			// Agar child ki urgency parent se kam hai tou swap
			if (heap[index].urgencyLevel < heap[parent].urgencyLevel) {
				Incident temp = heap[index];
				heap[index] = heap[parent];
				heap[parent] = temp;

				index = parent; // upar chalte jao
			}
			else {
				// Sahi jagah reach ho gaya
				break;
			}
		}
	}

	// heapifyDown:
	// Jab hum extractMin karte hain, root delete hota hai.
	// Last element ko root pe laya jata hai, phir usko neeche push karte hain
	// until proper sorted heap structure return ho jaye.
	void heapifyDown(int index) {
		while (true) {
			int smallest = index;
			int left = 2 * index + 1;
			int right = 2 * index + 2;

			// Left child smaller
			if (left < size && heap[left].urgencyLevel < heap[smallest].urgencyLevel) {
				smallest = left;
			}

			// Right child smaller
			if (right < size && heap[right].urgencyLevel < heap[smallest].urgencyLevel) {
				smallest = right;
			}

			// Agar koi child root se chhota hai tou swap & continue
			if (smallest != index) {
				Incident temp = heap[index];
				heap[index] = heap[smallest];
				heap[smallest] = temp;

				index = smallest; // ab neeche check chalayenge
			}
			else {
				// Perfect position mil gayi
				break;
			}
		}
	}

public:

	// Constructor; empty heap create karta hai
	IncidentMinHeap(int cap = 100) : capacity(cap), size(0) {
		heap = new Incident[capacity];
	}

	// Destructor; array free kar deta hai
	~IncidentMinHeap() {
		delete[] heap;
	}

	// insert:
	// New incident heap me push karta hai aur heapifyUp se uski proper jagah dhoondta hai.
	void insert(Incident incident) {
		if (size >= capacity) {
			cout << "Error: Heap is full. Cannot add more incidents.\n";
			return;
		}

		heap[size] = incident;   // end me add
		heapifyUp(size);         // upar shift if needed
		size++;

		cout << "Incident ID " << incident.incidentID << " logged successfully.\n";
	}

	// extractMin:
	// Sabse urgent (lowest urgencyLevel) incident remove kar deta hai.
	// Root remove hota hai, last element root banta hai then heapifyDown.
	Incident extractMin() {
		if (size == 0) {
			cout << "Error: Heap is empty. No pending incidents.\n";
			return Incident();  // empty incident object return
		}

		Incident minIncident = heap[0];    // Most urgent incident
		heap[0] = heap[size - 1];          // Replace root with last element
		size--;

		heapifyDown(0);  // Fix heap
		return minIncident;
	}

	// Simple helper functions
	bool isEmpty() {
		return size == 0;
	}

	int getSize() {
		return size;
	}

	// display:
	// Saare pending incidents show karta hai (heap ka raw form).
	void display() {
		if (size == 0) {
			cout << "No pending incidents.\n";
			return;
		}

		cout << "\n--- Pending Incidents ---\n";
		for (int i = 0; i < size; i++) {
			cout << "ID: " << heap[i].incidentID
				<< " | Type: " << heap[i].type
				<< " | Urgency: " << heap[i].urgencyLevel
				<< " | Location: " << heap[i].locationID
				<< endl;
		}
	}



	// FILE HANDLING
	
	// saveToFile:
	// Heap ka raw array file me save kr deta hai.
	void saveToFile(ofstream& file) {
		file << size << endl;
		for (int i = 0; i < size; i++) {
			file << heap[i].incidentID << " "
				<< heap[i].locationID << " "
				<< heap[i].type << " "
				<< heap[i].urgencyLevel << " "
				<< heap[i].status << " "
				<< heap[i].timeStamp << endl;
		}
	}

	// loadFromFile:
	// Direct file se heap recreate kar deta hai.
	void loadFromFile(ifstream& file) {
		file >> size;
		for (int i = 0; i < size; i++) {
			file >> heap[i].incidentID
				>> heap[i].locationID
				>> heap[i].type
				>> heap[i].urgencyLevel
				>> heap[i].status
				>> heap[i].timeStamp;
		}
	}
};



// |---------------------------------------------------------------------------------------|
//    HASH TABLE IMPLEMENTATION

// a single slot of linked list
struct HashNode {
	Vehicle vehicle;
	HashNode* next;

	// Constructor 
	// jab new node banate hain to vehicle set ho jata
	HashNode(Vehicle v) : vehicle(v), next(nullptr) {}
};


// main functionality 
class VehicleHashTable {
private:
	HashNode** table;  // linked lists array
	int capacity;      // table ke total slots


	// Hash Function
	// Yeh function string (vehicleID) ko number/index mein convert karega.
	int hashFunction(const char* key) {
		int hash = 0;
		int i = 0;

		// Char by char hash banana
		while (key[i] != '\0') {
			hash = (hash * 31 + key[i]) % capacity;
			i++;
		}
		return hash;
	}

public:

	// Constructor
	// sari values null se initialize kar deta hai.
	VehicleHashTable(int cap = 50) : capacity(cap) {
		table = new HashNode * [capacity];
		for (int i = 0; i < capacity; i++) {
			table[i] = nullptr;   // har slot khali start hoti hai
		}
	}

	// Destructor
	// memory free krdeta hai taake leak na ho.
	~VehicleHashTable() {
		for (int i = 0; i < capacity; i++) {
			HashNode* current = table[i];

			// Linked list delete karna slot by slot
			while (current != nullptr) {
				HashNode* temp = current;
				current = current->next;
				delete temp;  // delete node
			}
		}
		delete[] table;  // pura table free
	}


	// INSERT FUNCTION
	void insert(Vehicle vehicle) {
		int index = hashFunction(vehicle.vehicleID);
		HashNode* newNode = new HashNode(vehicle);

		// Agar slot khali hai tou seedha insert kar do
		if (table[index] == nullptr) {
			table[index] = newNode;
		}
		else {
			// Collision hue to chaining method
			HashNode* current = table[index];

			// Traverse until end
			while (current != nullptr) {

				// Check duplicate ID
				if (stringCompare(current->vehicle.vehicleID, vehicle.vehicleID)) {
					cout << "Error: Vehicle ID already exists.\n";
					delete newNode;
					return;
				}

				if (current->next == nullptr) break;
				current = current->next;
			}
			current->next = newNode;  // list ke end me insert
		}

		cout << "Vehicle " << vehicle.vehicleID << " added successfully.\n";
	}


	// SEARCH FUNCTION
	Vehicle* search(const char* vehicleID) {
		int index = hashFunction(vehicleID);
		HashNode* current = table[index];

		while (current != nullptr) {
			if (stringCompare(current->vehicle.vehicleID, vehicleID)) {
				return &(current->vehicle);   // vehicle mil gaya
			}
			current = current->next;
		}
		return nullptr;  // not found
	}


	// UPDATE VEHICLE STATUS
	bool updateStatus(const char* vehicleID, const char* newStatus) {
		Vehicle* vehicle = search(vehicleID);

		if (vehicle == nullptr) {
			cout << "Error: Vehicle " << vehicleID << " not found.\n";
			return false;
		}

		// Update status
		stringCopy(vehicle->status, newStatus);



		cout << "Vehicle " << vehicleID << " status updated to " << newStatus << ".\n";
		return true;
	}


	// REMOVE FUNCTION
	// Delete vehicle from hash table
	bool remove(const char* vehicleID) {
		int index = hashFunction(vehicleID);
		HashNode* current = table[index];
		HashNode* prev = nullptr;

		while (current != nullptr) {

			if (stringCompare(current->vehicle.vehicleID, vehicleID)) {

				// If removing first node of that slot
				if (prev == nullptr) {
					table[index] = current->next;
				}
				else {
					prev->next = current->next;
				}

				delete current;
				cout << "Vehicle " << vehicleID << " removed successfully.\n";
				return true;
			}

			prev = current;
			current = current->next;
		}

		cout << "Error: Vehicle " << vehicleID << " not found.\n";
		return false;
	}


	// DISPLAY ALL VEHICLES
	void display() {
		cout << "\n=== All Vehicles ===\n";
		bool found = false;

		for (int i = 0; i < capacity; i++) {
			HashNode* current = table[i];

			while (current != nullptr) {
				found = true;
				cout << "ID: " << current->vehicle.vehicleID
					<< " | Type: " << current->vehicle.type
					<< " | Status: " << current->vehicle.status
					<< " | Location: " << current->vehicle.currentLocationID << endl;

				current = current->next;
			}
		}

		if (!found) {
			cout << "No vehicles in system.\n";
		}
	}


	//  FIND CLOSEST AVAILABLE VEHICLE
	// Yeh BFS ya route-based search ka helper part hota hai.
	Vehicle* findClosestAvailable(const char* vehicleType, int* visitedLocations, int numLocations) {
		// Simple linear search through locations
		for (int j = 0; j < numLocations; j++) {

			int locID = visitedLocations[j];

			for (int i = 0; i < capacity; i++) {
				HashNode* current = table[i];

				while (current != nullptr) {

					// Vehicle available ho + type match ho + location match ho
					if (stringCompare(current->vehicle.type, vehicleType) &&
						stringCompare(current->vehicle.status, "Available") &&
						current->vehicle.currentLocationID == locID) {

						return &(current->vehicle); // found
					}

					current = current->next;
				}
			}
		}
		return nullptr;
	}


	//  SAVE TO FILE
	void saveToFile(ofstream& file) {
		int count = 0;

		// Pehle count find karte hain
		for (int i = 0; i < capacity; i++) {
			HashNode* current = table[i];
			while (current != nullptr) {
				count++;
				current = current->next;
			}
		}

		file << count << endl;

		// Ab actual data write karte hain
		for (int i = 0; i < capacity; i++) {
			HashNode* current = table[i];
			while (current != nullptr) {
				file << current->vehicle.vehicleID << " "
					<< current->vehicle.type << " "
					<< current->vehicle.currentLocationID << " "
					<< current->vehicle.status << endl;

				current = current->next;
			}
		}
	}


	//  LOAD FROM FILE
	void loadFromFile(ifstream& file) {
		int count;
		file >> count;

		for (int i = 0; i < count; i++) {
			Vehicle v;
			file >> v.vehicleID >> v.type >> v.currentLocationID >> v.status;

			// Insert back into hash table
			insert(v);
		}
	}
};



// |---------------------------------------------------------------------------------------|
// GRAPH IMPLEMENTATION 
// loc -> vertex
// roads -> edges

// EdgeNode
// Har road ko represent karta hai
struct EdgeNode {
	int destVertex; // jahan tk road jata hai
	int weight;
	EdgeNode* next;

	EdgeNode(int dest, int w) : destVertex(dest), weight(w), next(nullptr) {}
};


// QueueNode and SimpleQueue
// simple linked list based queue
struct QueueNode {
	int data;
	QueueNode* next;
	QueueNode(int val) : data(val), next(nullptr) {}
};

class SimpleQueue {
private:
	QueueNode* front;
	QueueNode* rear;

public:
	SimpleQueue() : front(nullptr), rear(nullptr) {}

	// poori queue ko free karta hai
	~SimpleQueue() {
		while (front != nullptr) {
			QueueNode* temp = front;
			front = front->next;
			delete temp;
		}
	}

	// New element ko queue k end me add karta hai
	void enqueue(int val) {
		QueueNode* newNode = new QueueNode(val);
		if (rear == nullptr) {
			front = rear = newNode; // empty queue case
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
	}

	// Queue ke front se element remove karta hai
	int dequeue() {
		if (front == nullptr) return -1; // empty queue
		QueueNode* temp = front;
		int val = front->data;
		front = front->next;

		if (front == nullptr) rear = nullptr; // queue empty now
		delete temp;
		return val;
	}

	bool isEmpty() {
		return front == nullptr;
	}
};


// CityMapGraph
// Linked list containing all nodes aur hrr node represent road 

class CityMapGraph {
private:
	EdgeNode** adjList; // har vertex ke liye head of linked list
	int numVertices;    // current locations
	int capacity;  // maximum allowed locations

public:

	// Constructor
	// adjacency list array create karta hai
	CityMapGraph(int cap = 100) : capacity(cap), numVertices(0) {
		adjList = new EdgeNode * [capacity];
		for (int i = 0; i < capacity; i++) {
			adjList[i] = nullptr; // initially sb empty lists
		}
	}

	// Destructor
	// saare EdgeNodes ko delete karta hai
	~CityMapGraph() {
		for (int i = 0; i < capacity; i++) {
			EdgeNode* current = adjList[i];
			while (current != nullptr) {
				EdgeNode* temp = current;
				current = current->next;
				delete temp;
			}
		}
		delete[] adjList;
	}

	// addLocation
	// New location add karta hai (basically numVertices barhata hai).
	void addLocation(int locationID) {
		if (locationID >= capacity) {
			cout << "Error: Location ID exceeds capacity.\n";
			return;
		}
		if (locationID >= numVertices) {
			numVertices = locationID + 1; // extend graph size
		}
		cout << "Location " << locationID << " added to city map.\n";
	}

	// removeLocation
	// Yeh location ke saare roads delete karta hai (outgoing edges)
	void removeLocation(int locationID) {
		if (locationID >= numVertices) {
			cout << "Error: Location " << locationID << " does not exist.\n";
			return;
		}

		// Is location wali adjacency list clear
		EdgeNode* current = adjList[locationID];
		while (current != nullptr) {
			EdgeNode* temp = current;
			current = current->next;
			delete temp;
		}
		adjList[locationID] = nullptr;

		// Baki locations se is location wali edges delete karna
		for (int i = 0; i < numVertices; i++) {
			if (i == locationID) continue;

			EdgeNode* prev = nullptr;
			EdgeNode* curr = adjList[i];

			while (curr != nullptr) {
				if (curr->destVertex == locationID) {
					// edge found tou delete it
					if (prev == nullptr) {
						adjList[i] = curr->next;
					}
					else {
						prev->next = curr->next;
					}
					EdgeNode* temp = curr;
					curr = curr->next;
					delete temp;
				}
				else {
					prev = curr;
					curr = curr->next;
				}
			}
		}
		cout << "Location " << locationID << " removed from city map.\n";
	}


	// addRoad
	// Undirected graph hai, isliye from->to aur to->from dono edges create hoti hain.
	void addRoad(int from, int to, int weight) {
		if (from >= capacity || to >= capacity) {
			cout << "Error: Invalid location ID.\n";
			return;
		}

		// from -> to
		EdgeNode* newEdge = new EdgeNode(to, weight);
		newEdge->next = adjList[from];
		adjList[from] = newEdge;

		// undirected, so reverse edge bhi
		EdgeNode* newEdge2 = new EdgeNode(from, weight);
		newEdge2->next = adjList[to];
		adjList[to] = newEdge2;

		cout << "Road added between " << from << " and " << to
			<< " (weight: " << weight << ").\n";
	}

	// removeRoad:
	// Dono directions se edges remove karta hai.
	void removeRoad(int from, int to) {
		if (from >= numVertices || to >= numVertices) {
			cout << "Error: Invalid location ID.\n";
			return;
		}

		// from -> to delete
		EdgeNode* prev = nullptr;
		EdgeNode* current = adjList[from];
		while (current != nullptr) {
			if (current->destVertex == to) {
				if (prev == nullptr) adjList[from] = current->next;
				else prev->next = current->next;
				delete current;
				break;
			}
			prev = current;
			current = current->next;
		}

		// to -> from delete
		prev = nullptr;
		current = adjList[to];
		while (current != nullptr) {
			if (current->destVertex == from) {
				if (prev == nullptr) adjList[to] = current->next;
				else prev->next = current->next;
				delete current;
				break;
			}
			prev = current;
			current = current->next;
		}

		cout << "Road removed between " << from << " and " << to << ".\n";
	}

	// bfsProximitySearch
	// BFS traversal 
	// Returns all reachable locations in visited order
	int* bfsProximitySearch(int startLocation, int& resultSize) {
		bool* visited = new bool[capacity];
		for (int i = 0; i < capacity; i++) visited[i] = false;

		int* result = new int[capacity];
		resultSize = 0;

		SimpleQueue queue;
		queue.enqueue(startLocation);
		visited[startLocation] = true;
		result[resultSize++] = startLocation;

		while (!queue.isEmpty()) {
			int current = queue.dequeue();
			EdgeNode* edge = adjList[current];

			while (edge != nullptr) {
				if (!visited[edge->destVertex]) {
					visited[edge->destVertex] = true;
					queue.enqueue(edge->destVertex);
					result[resultSize++] = edge->destVertex;
				}
				edge = edge->next;
			}
		}

		delete[] visited;
		return result;
	}

	// Display entire graph adjacency list form me
	void display() {
		cout << "\n=== City Map ===\n";
		for (int i = 0; i < numVertices; i++) {
			if (adjList[i] != nullptr) {
				cout << "Location " << i << " -> ";
				EdgeNode* edge = adjList[i];
				while (edge != nullptr) {
					cout << edge->destVertex << "(w:" << edge->weight << ") ";
					edge = edge->next;
				}
				cout << endl;
			}
		}
	}

	// saveToFile
	// Vertices aur undirected edges file me save karta hai.
	
	void saveToFile(ofstream& file) {
		file << numVertices << endl;

		int edgeCount = 0;
		for (int i = 0; i < numVertices; i++) {
			EdgeNode* edge = adjList[i];
			while (edge != nullptr) {
				// Duplicate edges avoid karne ke liye (i < dest) condition.
				if (i < edge->destVertex) edgeCount++; 
				edge = edge->next;
			}
		}

		file << edgeCount << endl;
		for (int i = 0; i < numVertices; i++) {
			EdgeNode* edge = adjList[i];
			while (edge != nullptr) {
				if (i < edge->destVertex) {
					file << i << " " << edge->destVertex
						<< " " << edge->weight << endl;
				}
				edge = edge->next;
			}
		}
	}

	// loadFromFile
	// Stored vertices aur roads ko graph me recreate karta hai.
	void loadFromFile(ifstream& file) {
		file >> numVertices;
		int edgeCount;
		file >> edgeCount;

		for (int i = 0; i < edgeCount; i++) {
			int from, to, weight;
			file >> from >> to >> weight;
			addRoad(from, to, weight);
		}
	}
};



// |---------------------------------------------------------------------------------------|
// AVL TREE IMPLEMENTATION 
struct HistoricalRecord {
	int incidentID;
	int priority;
	char timeClosed[30];
	int responseTime;
	char type[20];

	HistoricalRecord() {
		incidentID = 0;
		priority = 0;
		responseTime = 0;
		stringCopy(timeClosed, "");
		stringCopy(type, "");
	}
};

struct AVLNode {
	HistoricalRecord record;
	AVLNode* left;
	AVLNode* right;
	int height;

	AVLNode(HistoricalRecord rec) : record(rec), left(nullptr), right(nullptr), height(1) {}
};

class HistoricalAVL {
private:
	AVLNode* root;

	int getHeight(AVLNode* node) {
		return node == nullptr ? 0 : node->height;
	}

	int getBalance(AVLNode* node) {
		return node == nullptr ? 0 : getHeight(node->left) - getHeight(node->right);
	}

	int max(int a, int b) {
		return (a > b) ? a : b;
	}

	AVLNode* rightRotate(AVLNode* y) {
		AVLNode* x = y->left;
		AVLNode* T2 = x->right;

		x->right = y;
		y->left = T2;

		y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
		x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

		return x;
	}

	AVLNode* leftRotate(AVLNode* x) {
		AVLNode* y = x->right;
		AVLNode* T2 = y->left;

		y->left = x;
		x->right = T2;

		x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
		y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

		return y;
	}

	AVLNode* insert(AVLNode* node, HistoricalRecord record) {
		if (node == nullptr) {
			return new AVLNode(record);
		}

		if (record.incidentID < node->record.incidentID) {
			node->left = insert(node->left, record);
		}
		else if (record.incidentID > node->record.incidentID) {
			node->right = insert(node->right, record);
		}
		else {
			return node;
		}

		node->height = 1 + max(getHeight(node->left), getHeight(node->right));

		int balance = getBalance(node);

		// LL Case
		if (balance > 1 && record.incidentID < node->left->record.incidentID) {
			return rightRotate(node);
		}

		// RR Case
		if (balance < -1 && record.incidentID > node->right->record.incidentID) {
			return leftRotate(node);
		}

		// LR Case
		if (balance > 1 && record.incidentID > node->left->record.incidentID) {
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		// RL Case
		if (balance < -1 && record.incidentID < node->right->record.incidentID) {
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}

	AVLNode* search(AVLNode* node, int incidentID) {
		if (node == nullptr || node->record.incidentID == incidentID) {
			return node;
		}

		if (incidentID < node->record.incidentID) {
			return search(node->left, incidentID);
		}
		return search(node->right, incidentID);
	}

	void inOrderTraversal(AVLNode* node) {
		if (node != nullptr) {
			inOrderTraversal(node->left);
			cout << "ID: " << node->record.incidentID
				<< " | Type: " << node->record.type
				<< " | Priority: " << node->record.priority
				<< " | Response Time: " << node->record.responseTime
				<< " min | Closed: " << node->record.timeClosed << endl;
			inOrderTraversal(node->right);
		}
	}

	void saveToFile(AVLNode* node, ofstream& file, int& count) {
		if (node != nullptr) {
			count++;
			saveToFile(node->left, file, count);
			saveToFile(node->right, file, count);
		}
	}

	void writeNodes(AVLNode* node, ofstream& file) {
		if (node != nullptr) {
			file << node->record.incidentID << " "
				<< node->record.priority << " "
				<< node->record.timeClosed << " "
				<< node->record.responseTime << " "
				<< node->record.type << endl;
			writeNodes(node->left, file);
			writeNodes(node->right, file);
		}
	}

public:
	HistoricalAVL() : root(nullptr) {}

	void insert(HistoricalRecord record) {
		root = insert(root, record);
		cout << "Historical record for Incident " << record.incidentID << " saved.\n";
	}

	bool search(int incidentID) {
		AVLNode* result = search(root, incidentID);
		if (result != nullptr) {
			cout << "Found - ID: " << result->record.incidentID
				<< " | Type: " << result->record.type
				<< " | Priority: " << result->record.priority
				<< " | Closed: " << result->record.timeClosed << endl;
			return true;
		}
		cout << "Incident ID " << incidentID << " not found in historical records.\n";
		return false;
	}

	void generateReport() {
		if (root == nullptr) {
			cout << "No historical records available.\n";
			return;
		}
		cout << "\n=== Historical Report (Sorted by Incident ID) ===\n";
		inOrderTraversal(root);
	}

	void saveToFile(ofstream& file) {
		int count = 0;
		saveToFile(root, file, count);
		file << count << endl;
		writeNodes(root, file);
	}

	void loadFromFile(ifstream& file) {
		int count;
		file >> count;
		for (int i = 0; i < count; i++) {
			HistoricalRecord rec;
			file >> rec.incidentID >> rec.priority >> rec.timeClosed
				>> rec.responseTime >> rec.type;
			insert(rec);
		}
	}
};


// |---------------------------------------------------------------------------------------|
// QUEUE FOR MAINTENANCE 
struct TaskNode {
	char taskDescription[100];
	char vehicleID[20];
	TaskNode* next;

	TaskNode() : next(nullptr) {
		stringCopy(taskDescription, "");
		stringCopy(vehicleID, "");
	}
};

class TaskQueue {
private:
	TaskNode* front;
	TaskNode* rear;
	int size;

public:
	TaskQueue() : front(nullptr), rear(nullptr), size(0) {}

	~TaskQueue() {
		while (front != nullptr) {
			TaskNode* temp = front;
			front = front->next;
			delete temp;
		}
	}

	void enqueue(const char* taskDesc, const char* vehicleID) {
		TaskNode* newNode = new TaskNode();
		stringCopy(newNode->taskDescription, taskDesc);
		stringCopy(newNode->vehicleID, vehicleID);

		if (rear == nullptr) {
			front = rear = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
		size++;
		cout << "Maintenance task for " << vehicleID << " added to queue.\n";
	}

	void dequeue() {
		if (front == nullptr) {
			cout << "No pending maintenance tasks.\n";
			return;
		}

		TaskNode* temp = front;
		cout << "Processing task: " << temp->taskDescription
			<< " for vehicle " << temp->vehicleID << endl;
		front = front->next;
		if (front == nullptr) {
			rear = nullptr;
		}
		delete temp;
		size--;
	}

	void display() {
		if (front == nullptr) {
			cout << "No pending maintenance tasks.\n";
			return;
		}

		cout << "\n=== Pending Maintenance Tasks ===\n";
		TaskNode* current = front;
		int count = 1;
		while (current != nullptr) {
			cout << count++ << ". " << current->taskDescription
				<< " - Vehicle: " << current->vehicleID << endl;
			current = current->next;
		}
	}

	void saveToFile(ofstream& file) {
		file << size << endl;
		TaskNode* current = front;
		while (current != nullptr) {
			file << current->taskDescription << " " << current->vehicleID << endl;
			current = current->next;
		}
	}

	void loadFromFile(ifstream& file) {
		int count;
		file >> count;
		for (int i = 0; i < count; i++) {
			char desc[100], vID[20];
			file >> desc >> vID;
			enqueue(desc, vID);
		}
	}
};



// |---------------------------------------------------------------------------------------|
// STACK FOR COMMAND HISTORY
struct CommandNode {
	char command[200];
	CommandNode* next;

	CommandNode() : next(nullptr) {
		stringCopy(command, "");
	}
};

class CommandStack {
private:
	CommandNode* top;
	int size;
	int maxSize;

public:
	CommandStack(int max = 50) : top(nullptr), size(0), maxSize(max) {}

	~CommandStack() {
		while (top != nullptr) {
			CommandNode* temp = top;
			top = top->next;
			delete temp;
		}
	}

	void push(const char* command) {
		CommandNode* newNode = new CommandNode();
		stringCopy(newNode->command, command);
		newNode->next = top;
		top = newNode;
		size++;

		// Maintain max size
		if (size > maxSize) {
			CommandNode* current = top;
			for (int i = 0; i < maxSize - 1; i++) {
				current = current->next;
			}
			CommandNode* temp = current->next;
			current->next = nullptr;
			delete temp;
			size--;
		}
	}

	void pop() {
		if (top == nullptr) {
			cout << "No command history available.\n";
			return;
		}

		cout << "Last command: " << top->command << endl;
		CommandNode* temp = top;
		top = top->next;
		delete temp;
		size--;
	}

	void peek() {
		if (top == nullptr) {
			cout << "No command history available.\n";
			return;
		}
		cout << "Last command: " << top->command << endl;
	}

	void display() {
		if (top == nullptr) {
			cout << "No command history available.\n";
			return;
		}

		cout << "\n=== Command History (Recent First) ===\n";
		CommandNode* current = top;
		int count = 1;
		while (current != nullptr && count <= 10) {
			cout << count++ << ". " << current->command << endl;
			current = current->next;
		}
	}

	void saveToFile(ofstream& file) {
		file << size << endl;
		CommandNode* current = top;
		while (current != nullptr) {
			file << current->command << endl;
			current = current->next;
		}
	}

	void loadFromFile(ifstream& file) {
		int count;
		file >> count;
		file.ignore();
		char** commands = new char* [count];
		for (int i = 0; i < count; i++) {
			commands[i] = new char[200];
			file.getline(commands[i], 200);
		}
		for (int i = count - 1; i >= 0; i--) {
			push(commands[i]);
			delete[] commands[i];
		}
		delete[] commands;
	}
};



// |---------------------------------------------------------------------------------------|
// MAIN SYSTEM CLASS 
class ERDS {
private:
	IncidentMinHeap* incidentHeap;
	VehicleHashTable* vehicleTable;
	CityMapGraph* cityMap;
	HistoricalAVL* historicalTree;
	TaskQueue* maintenanceQueue;
	CommandStack* commandHistory;
	int nextIncidentID;
	Incident* activeIncidents;
	int maxActiveIncidents;
	int activeIncidentCount;

public:
	ERDS() {
		incidentHeap = new IncidentMinHeap(100);
		vehicleTable = new VehicleHashTable(50);
		cityMap = new CityMapGraph(100);
		historicalTree = new HistoricalAVL();
		maintenanceQueue = new TaskQueue();
		commandHistory = new CommandStack(50);
		nextIncidentID = 1001;
		maxActiveIncidents = 100;
		activeIncidents = new Incident[maxActiveIncidents];
		activeIncidentCount = 0;
	}

	~ERDS() {
		delete incidentHeap;
		delete vehicleTable;
		delete cityMap;
		delete historicalTree;
		delete maintenanceQueue;
		delete commandHistory;
		delete[] activeIncidents;
	}

	void logNewIncident() {
		Incident incident;
		incident.incidentID = nextIncidentID++;

		cout << "\nEnter incident location ID: ";
		cin >> incident.locationID;

		cout << "Enter incident type (Medical/Fire/Crime): ";
		cin >> incident.type;

		cout << "Enter urgency level (1=High, 5=Low): ";
		cin >> incident.urgencyLevel;

		if (incident.urgencyLevel < 1 || incident.urgencyLevel > 5) {
			cout << "Error: Invalid urgency level. Must be between 1 and 5.\n";
			nextIncidentID--;
			return;
		}

		stringCopy(incident.status, "Pending");
		stringCopy(incident.timeStamp, "2025-12-08");

		incidentHeap->insert(incident);

		if (activeIncidentCount < maxActiveIncidents) {
			activeIncidents[activeIncidentCount++] = incident;
		}

		char cmd[100];
		stringCopy(cmd, "Logged Incident ID: ");
		char idStr[20];
		intToString(incident.incidentID, idStr);
		int len = stringLength(cmd);
		stringCopy(cmd + len, idStr);
		commandHistory->push(cmd);
	}

	void dispatchNextIncident() {
		if (incidentHeap->isEmpty()) {
			cout << "Error: Heap is empty. No pending incidents.\n";
			return;
		}

		Incident incident = incidentHeap->extractMin();
		cout << "\nDispatching Incident ID: " << incident.incidentID
			<< " (Type: " << incident.type << ", Urgency: " << incident.urgencyLevel << ")\n";

		char vehicleType[20];
		if (stringCompare(incident.type, "Medical")) {
			stringCopy(vehicleType, "Ambulance");
		}
		else if (stringCompare(incident.type, "Fire")) {
			stringCopy(vehicleType, "Fire Truck");
		}
		else {
			stringCopy(vehicleType, "Police Car");
		}

		int resultSize;
		int* locations = cityMap->bfsProximitySearch(incident.locationID, resultSize);

		Vehicle* closestVehicle = vehicleTable->findClosestAvailable(vehicleType, locations, resultSize);

		if (closestVehicle != nullptr) {
			cout << "Dispatching " << closestVehicle->vehicleID << " to location "
				<< incident.locationID << endl;
			vehicleTable->updateStatus(closestVehicle->vehicleID, "En Route", incident.locationID);

			stringCopy(incident.status, "Dispatched");

			for (int i = 0; i < activeIncidentCount; i++) {
				if (activeIncidents[i].incidentID == incident.incidentID) {
					activeIncidents[i] = incident;
					break;
				}
			}

			char cmd[200];
			stringCopy(cmd, "Dispatched ");
			int len = stringLength(cmd);
			stringCopy(cmd + len, closestVehicle->vehicleID);
			len = stringLength(cmd);
			stringCopy(cmd + len, " for Incident ");
			len = stringLength(cmd);
			char idStr[20];
			intToString(incident.incidentID, idStr);
			stringCopy(cmd + len, idStr);
			commandHistory->push(cmd);
		}
		else {
			cout << "Error: No available vehicles of type [" << vehicleType
				<< "] found within proximity.\n";
		}

		delete[] locations;
	}

	void resolveIncident() {
		int incidentID;
		cout << "\nEnter Incident ID to resolve: ";
		cin >> incidentID;

		char vehicleID[20];
		cout << "Enter Vehicle ID that handled this incident: ";
		cin >> vehicleID;

		Incident* foundIncident = nullptr;
		for (int i = 0; i < activeIncidentCount; i++) {
			if (activeIncidents[i].incidentID == incidentID) {
				foundIncident = &activeIncidents[i];
				break;
			}
		}

		if (vehicleTable->updateStatus(vehicleID, "Available")) {
			HistoricalRecord record;
			record.incidentID = incidentID;

			if (foundIncident != nullptr) {
				record.priority = foundIncident->urgencyLevel;
				stringCopy(record.type, foundIncident->type);
			}
			else {
				record.priority = 1;
				stringCopy(record.type, "Unknown");
			}

			stringCopy(record.timeClosed, "2025-12-08");
			record.responseTime = 15;

			historicalTree->insert(record);

			char cmd[100];
			stringCopy(cmd, "Resolved Incident ID: ");
			char idStr[20];
			intToString(incidentID, idStr);
			int len = stringLength(cmd);
			stringCopy(cmd + len, idStr);
			commandHistory->push(cmd);

			cout << "Incident " << incidentID << " resolved successfully.\n";
		}
	}

	void addVehicle() {
		Vehicle vehicle;
		cout << "\nEnter Vehicle ID: ";
		cin >> vehicle.vehicleID;

		cout << "Enter Vehicle Type (Ambulance/Fire Truck/Police Car): ";
		cin.ignore();
		cin.getline(vehicle.type, 20);

		cout << "Enter Current Location ID: ";
		cin >> vehicle.currentLocationID;

		stringCopy(vehicle.status, "Available");

		vehicleTable->insert(vehicle);

		char cmd[100];
		stringCopy(cmd, "Added Vehicle: ");
		int len = stringLength(cmd);
		stringCopy(cmd + len, vehicle.vehicleID);
		commandHistory->push(cmd);
	}

	void updateVehicleStatus() {
		char vehicleID[20], status[20];
		int location;

		cout << "\nEnter Vehicle ID: ";
		cin >> vehicleID;

		cout << "Enter new status (Available/En Route/Maintenance): ";
		cin.ignore();
		cin.getline(status, 20);

		cout << "Enter new location ID (or -1 to keep current): ";
		cin >> location;

		if (vehicleTable->updateStatus(vehicleID, status, location)) {
			char cmd[200];
			stringCopy(cmd, "Updated ");
			int len = stringLength(cmd);
			stringCopy(cmd + len, vehicleID);
			len = stringLength(cmd);
			stringCopy(cmd + len, " status to ");
			len = stringLength(cmd);
			stringCopy(cmd + len, status);
			commandHistory->push(cmd);
		}
	}

	void addMapLocation() {
		int locationID;
		cout << "\nEnter Location ID to add: ";
		cin >> locationID;
		cityMap->addLocation(locationID);

		char cmd[100];
		stringCopy(cmd, "Added Location: ");
		char idStr[20];
		intToString(locationID, idStr);
		int len = stringLength(cmd);
		stringCopy(cmd + len, idStr);
		commandHistory->push(cmd);
	}

	void removeMapLocation() {
		int locationID;
		cout << "\nEnter Location ID to remove: ";
		cin >> locationID;
		cityMap->removeLocation(locationID);

		char cmd[100];
		stringCopy(cmd, "Removed Location: ");
		char idStr[20];
		intToString(locationID, idStr);
		int len = stringLength(cmd);
		stringCopy(cmd + len, idStr);
		commandHistory->push(cmd);
	}

	void addRoad() {
		int from, to, weight;
		cout << "\nEnter starting location ID: ";
		cin >> from;
		cout << "Enter destination location ID: ";
		cin >> to;
		cout << "Enter road weight (travel time): ";
		cin >> weight;

		cityMap->addRoad(from, to, weight);

		char cmd[100];
		stringCopy(cmd, "Added Road: ");
		char fromStr[20], toStr[20];
		intToString(from, fromStr);
		intToString(to, toStr);
		int len = stringLength(cmd);
		stringCopy(cmd + len, fromStr);
		len = stringLength(cmd);
		stringCopy(cmd + len, " to ");
		len = stringLength(cmd);
		stringCopy(cmd + len, toStr);
		commandHistory->push(cmd);
	}

	void removeRoad() {
		int from, to;
		cout << "\nEnter starting location ID: ";
		cin >> from;
		cout << "Enter destination location ID: ";
		cin >> to;

		cityMap->removeRoad(from, to);

		char cmd[100];
		stringCopy(cmd, "Removed Road: ");
		char fromStr[20], toStr[20];
		intToString(from, fromStr);
		intToString(to, toStr);
		int len = stringLength(cmd);
		stringCopy(cmd + len, fromStr);
		len = stringLength(cmd);
		stringCopy(cmd + len, " to ");
		len = stringLength(cmd);
		stringCopy(cmd + len, toStr);
		commandHistory->push(cmd);
	}

	void saveSystemState() {
		ofstream file("erds_state.txt");
		if (!file) {
			cout << "Error: Could not create save file.\n";
			return;
		}

		incidentHeap->saveToFile(file);
		vehicleTable->saveToFile(file);
		cityMap->saveToFile(file);
		historicalTree->saveToFile(file);
		maintenanceQueue->saveToFile(file);
		commandHistory->saveToFile(file);
		file << nextIncidentID << endl;

		file.close();
		cout << "System state saved successfully.\n";
	}

	void loadSystemState() {
		ifstream file("erds_state.txt");
		if (!file) {
			cout << "No previous state found. Starting fresh.\n";
			return;
		}

		incidentHeap->loadFromFile(file);
		vehicleTable->loadFromFile(file);
		cityMap->loadFromFile(file);
		historicalTree->loadFromFile(file);
		maintenanceQueue->loadFromFile(file);
		commandHistory->loadFromFile(file);
		file >> nextIncidentID;

		file.close();
		cout << "System state loaded successfully.\n";
	}

	void displayMenu() {
		cout << "\n========================================\n";
		cout << "  EMERGENCY RESPONSE DISPATCH SYSTEM\n";
		cout << "========================================\n";
		cout << "1. Log New Incident\n";
		cout << "2. Dispatch Next Incident\n";
		cout << "3. Resolve/Close Incident\n";
		cout << "4. Add Vehicle\n";
		cout << "5. Remove Vehicle\n";
		cout << "6. Update Vehicle Status\n";
		cout << "7. Add Map Location\n";
		cout << "8. Remove Map Location\n";
		cout << "9. Add Road\n";
		cout << "10. Remove Road\n";
		cout << "11. View Pending Incidents\n";
		cout << "12. View All Vehicles\n";
		cout << "13. View City Map\n";
		cout << "14. Add Maintenance Task\n";
		cout << "15. Process Maintenance Task\n";
		cout << "16. View Maintenance Queue\n";
		cout << "17. View Command History\n";
		cout << "18. Generate Historical Report\n";
		cout << "19. Search Historical Record\n";
		cout << "20. Save System State\n";
		cout << "21. Load System State\n";
		cout << "0. Exit\n";
		cout << "========================================\n";
		cout << "Enter your choice: ";
	}

	void run() {
		loadSystemState();

		int choice;
		do {
			displayMenu();
			cin >> choice;

			switch (choice) {
			case 1: logNewIncident(); break;
			case 2: dispatchNextIncident(); break;
			case 3: resolveIncident(); break;
			case 4: addVehicle(); break;
			case 5: {
				char vID[20];
				cout << "Enter Vehicle ID to remove: ";
				cin >> vID;
				vehicleTable->remove(vID);
				break;
			}
			case 6: updateVehicleStatus(); break;
			case 7: addMapLocation(); break;
			case 8: removeMapLocation(); break;
			case 9: addRoad(); break;
			case 10: removeRoad(); break;
			case 11: incidentHeap->display(); break;
			case 12: vehicleTable->display(); break;
			case 13: cityMap->display(); break;
			case 14: {
				char desc[100], vID[20];
				cout << "Enter task description: ";
				cin >> desc;
				cout << "Enter vehicle ID: ";
				cin >> vID;
				maintenanceQueue->enqueue(desc, vID);
				break;
			}
			case 15: maintenanceQueue->dequeue(); break;
			case 16: maintenanceQueue->display(); break;
			case 17: commandHistory->display(); break;
			case 18: historicalTree->generateReport(); break;
			case 19: {
				int id;
				cout << "Enter Incident ID to search: ";
				cin >> id;
				historicalTree->search(id);
				break;
			}
			case 20: saveSystemState(); break;
			case 21: loadSystemState(); break;
			case 0:
				saveSystemState();
				cout << "Exiting system. Goodbye!\n";
				break;
			default: cout << "Invalid choice. Please try again.\n";
			}
		} while (choice != 0);
	}
};





// |---------------------------------------------------------------------------------------|
// MAIN FUNCTION
int main() {
	ERDS system;
	system.run();
	return 0;

}