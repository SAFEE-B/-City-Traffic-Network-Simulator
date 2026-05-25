#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>
#include <limits.h>
#include <algorithm>
#include <SFML/Graphics.hpp>

using namespace std;

struct Position {
    float x, y;
};


class Graph;
class QueueNode
{
public:
    int vertex;
    int distance;

    QueueNode(int v = 0, int d = 0) : vertex(v), distance(d) {}
};

class PriorityQueue
{
    QueueNode heap[30];
    int size;

    void heapifyUp(int index)
    {
        while (index > 0 && heap[parent(index)].distance > heap[index].distance)
        {
            swap(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }

    void heapifyDown(int index)
    {
        int smallest = index;
        int leftChild = left(index);
        int rightChild = right(index);

        if (leftChild < size && heap[leftChild].distance < heap[smallest].distance)
        {
            smallest = leftChild;
        }

        if (rightChild < size && heap[rightChild].distance < heap[smallest].distance)
        {
            smallest = rightChild;
        }

        if (smallest != index)
        {
            swap(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    int parent(int index) { return (index - 1) / 2; }
    int left(int index) { return 2 * index + 1; }
    int right(int index) { return 2 * index + 2; }

public:
    PriorityQueue() : size(0) {}

    bool isEmpty() { return size == 0; }

    void push(int vertex, int distance)
    {
        heap[size] = QueueNode(vertex, distance);
        heapifyUp(size);
        size++;
    }

    QueueNode pop()
    {
        QueueNode root = heap[0];
        heap[0] = heap[--size];
        heapifyDown(0);
        return root;
    }
};

class SignalManageNode
{
public:
    string vehicle;
    int priorityStatus;
    int vehicleNum;
    SignalManageNode(string v = "Nan", int d = 0, int num = 0) : vehicle(v), priorityStatus(d), vehicleNum(num) {}
};

class SignalManageQueue
{
    SignalManageNode heap[40];
    char commingFrom;
    int size;

    void heapifyUp(int index)
    {
        while (index > 0 && heap[parent(index)].priorityStatus > heap[index].priorityStatus)
        {
            swap(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }

    void heapifyDown(int index)
    {
        int smallest = index;
        int leftChild = left(index);
        int rightChild = right(index);

        if (leftChild < size && heap[leftChild].priorityStatus < heap[smallest].priorityStatus)
        {
            smallest = leftChild;
        }

        if (rightChild < size && heap[rightChild].priorityStatus < heap[smallest].priorityStatus)
        {
            smallest = rightChild;
        }

        if (smallest != index)
        {
            swap(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    int parent(int index) { return (index - 1) / 2; }
    int left(int index) { return 2 * index + 1; }
    int right(int index) { return 2 * index + 2; }

public:
    SignalManageQueue() : size(0)
    {
        commingFrom = '-';
    }
    bool isEmpty() { return size == 0; }

    void push(string vehicleName, int priorityStatus, int vehicleNum)
    {
        if (size >= 30)
        {
            cerr << "Error: Queue overflow, cannot add more vehicles!" << endl;
            return;
        }
        heap[size] = SignalManageNode(vehicleName, priorityStatus, vehicleNum);
        heapifyUp(size);
        size++;
    }
    void setCommingFrom(char s)
    {
        commingFrom = s;
    }
    char getCommingFrom()
    {
        return commingFrom;
    }

    int pop()
    {
        SignalManageNode root = heap[0];
        heap[0] = heap[--size];
        heapifyDown(0);
        return root.vehicleNum;
    }
};
class SignalManager
{
    SignalManageQueue* signalOfEachSide;
    int numOfIncommingRoads;
    int totalGreenTime;
    int currentGreenTime;
    int countRotater;

public:
    SignalManager(int numofIncommingEdges, int greenTime) : totalGreenTime(greenTime), numOfIncommingRoads(numofIncommingEdges), currentGreenTime(0), countRotater(0)
    {
        if (numofIncommingEdges != 0)
            signalOfEachSide = new SignalManageQueue[numofIncommingEdges]();
        cout << numofIncommingEdges;
    }

    void addVehicle(char commingFrom, string vehicleName, int priority, int vehicleNum)
    {
        for (int a = 0; a < numOfIncommingRoads; a++)
        {
            if (commingFrom == signalOfEachSide[a].getCommingFrom())
            {
                signalOfEachSide[a].push(vehicleName, priority, vehicleNum);
                break;
            }
            else if (signalOfEachSide[a].getCommingFrom() == '-')
            {
                signalOfEachSide[a].setCommingFrom(commingFrom);
                signalOfEachSide[a].push(vehicleName, priority, vehicleNum);
            }
        }
    }
    int makeCarsMove()
    {
        if (numOfIncommingRoads != 0)
        {
            if (!signalOfEachSide[countRotater].isEmpty())
            {
                int whichCarGotThrough = signalOfEachSide[countRotater].pop();
                currentGreenTime++;
                if (currentGreenTime >= totalGreenTime)
                {
                    currentGreenTime = 0;
                    countRotater++;
                    if (countRotater >= numOfIncommingRoads)
                    {
                        countRotater = 0;
                    }
                }
                return whichCarGotThrough;
            }
            else
            {
                currentGreenTime++;
                if (currentGreenTime >= totalGreenTime)
                {
                    currentGreenTime = 0;
                    countRotater++;
                    if (countRotater >= numOfIncommingRoads)
                    {
                        countRotater = 0;
                    }
                }
                return -1;
            }
        }
        return -1;
    }
    char getWhichSideIsOpen()
    {
        if (numOfIncommingRoads != 0)
            return (signalOfEachSide[countRotater].getCommingFrom());
        else
            return '-';
    }
};

class TrafficMonitor
{
public:
    int vehicleCount[26][26];
    TrafficMonitor()
    {

        for (int i = 0; i < 26; i++)
        {
            for (int j = 0; j < 26; j++)
            {
                vehicleCount[i][j] = 0;
            }
        }
    }


    void incrementVehicleCount(int start, int end)
    {

        vehicleCount[start][end]++;
    }


    void decrementVehicleCount(int start, int end)
    {

        if (vehicleCount[start][end] > 0)
        {
            vehicleCount[start][end]--;
        }
    }


    int getVehicleCount(int start, int end)
    {
        return vehicleCount[start][end];
    }
};

class Vehicle
{
public:
    string vehicleID;
    char start;
    char end;
    char path[26];
    int pathLength;
    int currentTime;
    int totalTime;
    int currentPosition;
    bool waitingAtSignal;
    int priority;
    bool hasReached;

    Vehicle() : pathLength(0), currentPosition(0), waitingAtSignal(false), priority(3), totalTime(0), currentTime(0), hasReached(false) {}

    char getGoingToVertex()
    {
        if (hasReached == true)
        {
            return '-';
        }
        return path[currentPosition + 1];
    }
    void initialize(string vehicleID, char start, char end, char path[], int pathLength, int priority = 3)
    {
        this->vehicleID = vehicleID;
        this->start = start;
        this->end = end;
        this->pathLength = pathLength;
        this->currentPosition = 0;
        this->priority = priority;
        for (int i = 0; i < pathLength; i++)
        {
            this->path[i] = path[i];
        }
    }
    char GetGoingTo()
    {
        if (hasReached == true)
        {
            return '-';
        }
        return path[currentPosition + 1];
    }
    char CommingFrom()
    {
        return path[currentPosition];
    }
    void setNewTravelTimes(int time)
    {
        totalTime = time;
    }
    char* getPath() {
        return path;
    }
    int getCurrentTime() {
        return currentTime;
    }
    int getTotalTime() {
        return totalTime;
    }
    int getPathLength() {
        return pathLength;
    }




    void moveToNextRoad(TrafficMonitor& monitor)
    {
        int u = path[currentPosition] - 'A';
        int v = path[currentPosition + 1] - 'A';
        monitor.decrementVehicleCount(u, v);
        // cout<<":qweqweqwew";
        currentPosition++;
        if (currentPosition < pathLength - 1)
        {
            // cout<<"!@#@!#!@#";
            u = path[currentPosition] - 'A';
            v = path[currentPosition + 1] - 'A';
            monitor.incrementVehicleCount(u, v);
            waitingAtSignal = false;
        }
        else
        {
            waitingAtSignal = true;
            // cout<<"PREMANENET WAIT";
            hasReached = true;
        }
    }

    void move(SignalManager* signal, int vehicleNum)
    {
        if (hasReached == true)
        {
            return;
        }
        if (currentPosition < pathLength - 1)
        {
            cout << "3";
            if (currentTime < totalTime && waitingAtSignal == false)
            {
                currentTime++;
            }
            else
            {
                cout << "4";
                if (waitingAtSignal == false)
                {
                    waitingAtSignal = true;
                    signal->addVehicle(path[currentPosition], vehicleID, priority, vehicleNum);
                }
            }
        }
    }

    char getCurrentPosition()
    {
        return path[currentPosition];
    }
};

class vertexNode
{
public:
    int edgeNum;
    int weight;

    vertexNode* next;
    vertexNode(int edgeNum, int weight)
    {
        this->edgeNum = edgeNum;
        this->weight = weight;
        this->next = nullptr;
    }
};

class Graph
{
    vertexNode* arr[26];
    int nodeCount;
    Position nodePositions[26];
    char indexToNode[26];
    SignalManager* signalManage[26];
    int greenTimes[26];
    string roadStatus[26][26];
    int incommingRoadsToVertex[26];
    TrafficMonitor monitor;

public:
    Vehicle vehicles[100];
    int vehicleCount;

    Graph() : nodeCount(0) {
        for (int i = 0; i < 26; i++) {
            arr[i] = nullptr;
            indexToNode[i] = '\0';
            greenTimes[i] = 0;
            for (int j = 0; j < 26; j++) {
                roadStatus[i][j] = "Clear";
            }
            incommingRoadsToVertex[i] = 0;

            // Initialize node positions (example positions)
            nodePositions[i] = { 100.0f + (i % 6) * 100.0f, 100.0f + (i / 6) * 100.0f };
        }

        readGraphFromFile("road_network.csv");
        readTrafficSignalsFromFile("traffic_signals.csv");
        readRoadStatusFromFile("road_closures.csv");
        readVehiclesFromFile("vehicles.csv");
        readEmergencyVehiclesFromFile("emergency_vehicles.csv");
        setSignalManagerRoads();
    }


    Position getNodePosition(char node) {
        int index = node - 'A';
        return nodePositions[index];
    }
    void setSignalManagerRoads()
    {
        for (int i = 0; i < 26; i++)
        {
            signalManage[i] = new SignalManager(incommingRoadsToVertex[i], greenTimes[i]);
        }
    }
    int getTravelTime(char start, char end)
    {
        if (end == '-')
        {
            return 0;
        }
        int startNode = start - 'A';
        int endNode = end - 'A';
        vertexNode* currentptr = arr[startNode];
        while (currentptr->edgeNum != endNode && currentptr->next != nullptr)
        {
            currentptr = currentptr->next;
        }
        return currentptr->weight;
    }

    void addNode(char node)
    {
        int index = node - 'A';
        if (indexToNode[index] == '\0')
        {
            indexToNode[index] = node;
            nodeCount++;
        }
    }

    void addVertex(char start, char end, int weight)
    {
        addNode(start);
        addNode(end);
        int vertexNumberStart = start - 'A';
        int vertexNumberEnd = end - 'A';
        incommingRoadsToVertex[vertexNumberEnd] += 1;


        vertexNode* newEdge = new vertexNode(vertexNumberEnd, weight);
        if (arr[vertexNumberStart] == nullptr)
        {
            arr[vertexNumberStart] = newEdge;
        }
        else
        {
            vertexNode* current = arr[vertexNumberStart];
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newEdge;
        }
    }

    void addGreenTime(char intersection, int greenTime)
    {
        int index = intersection - 'A';
        greenTimes[index] = greenTime;
    }
    void recalculateRoutesForAffectedVehicles(char blockedStart, char blockedEnd)
    {
        for (int i = 0; i < vehicleCount; i++)
        {
            Vehicle& vehicle = vehicles[i];

            for (int j = vehicle.currentPosition; j < vehicle.pathLength - 1; j++)
            {
                if (vehicle.path[j] == blockedStart && vehicle.path[j + 1] == blockedEnd)
                {
                    cout << "Recalculating route for vehicle " << vehicle.vehicleID << " due to blocked road..." << endl;

                    char newPath[26];
                    int newPathLength;
                    bool isEmergency = (vehicle.priority == 1 || vehicle.priority == 2);

                    aStarSearch(vehicle.path[vehicle.currentPosition], vehicle.end, newPath, newPathLength, isEmergency);

                    if (newPathLength > 0)
                    {
                        vehicle.initialize(vehicle.vehicleID, vehicle.path[vehicle.currentPosition], vehicle.end, newPath, newPathLength, vehicle.priority);
                        vehicle.setNewTravelTimes(getTravelTime(newPath[0], newPath[1]));
                        cout << "New route for vehicle " << vehicle.vehicleID << ": ";
                        for (int k = 0; k < newPathLength; k++)
                        {
                            cout << newPath[k];
                            if (k < newPathLength - 1)
                            {
                                cout << " -> ";
                            }
                        }
                        cout << endl;
                    }
                    else
                    {
                        cerr << "Error: No alternative route found for vehicle " << vehicle.vehicleID << endl;
                        vehicle.hasReached = true;
                    }

                    break;
                }
            }
        }
    }

    void blockRoad(char start, char end)
    {
        int startIndex = start - 'A';
        int endIndex = end - 'A';

        if (roadStatus[startIndex][endIndex] == "Blocked")
        {
            cout << "Road from " << start << " to " << end << " is already blocked." << endl;
            return;
        }


        this->addRoadStatus(startIndex, endIndex, "Blocked");
        cout << "Road from " << start << " to " << end << " has been blocked." << endl;


        recalculateRoutesForAffectedVehicles(start, end);
    }

    void display()
    {
        cout << "---------- Traffic Display ----------\n";


        cout << "Signal Status:\n";
        cout << "Intersection Green:  ";
        for (int i = 0; i < 26; i++)
        {
            if (signalManage[i] != nullptr)
            {
                cout << " (" << indexToNode[i] << ":";
                char currentRoad = signalManage[i]->getWhichSideIsOpen();
                if (currentRoad != '-')
                {
                    cout << currentRoad << ")  ";
                }
                else
                {
                    cout << "Red for all) ";
                }
            }
        }
        cout << "--------------------------------------\n";


        cout << "Vehicle Details:\n";
        for (int i = 0; i < vehicleCount; i++)
        {
            Vehicle& vehicle = vehicles[i];
            cout << "(ID: " << vehicle.vehicleID << ") ";
            cout << "(Pos: " << vehicle.getCurrentPosition() << " -> ";
            cout << (vehicle.currentPosition + 1 < vehicle.pathLength ? vehicle.GetGoingTo() : 'X') << ") ";
            cout << " (Time: " << vehicle.currentTime << "/" << vehicle.totalTime << " s) ";
            cout << " (RemainPath: ";
            for (int j = vehicle.currentPosition + 1; j < vehicle.pathLength; j++)
            {
                cout << vehicle.path[j];
                if (j < vehicle.pathLength - 1)
                    cout << "->";
            }
            cout << ") ";
            if (vehicle.currentPosition + 1 >= vehicle.pathLength)
                cout << "-";
            cout << " ";
            cout << "AtSignal: " << (vehicle.waitingAtSignal ? "Yes" : "No") << "\n";
        }

        cout << "--------------------------------------\n";

        // Display road status from TrafficMonitor
        // cout << "Road Status:\n";
        // for (int i = 0; i < 26; i++)
        // {
        //     for (int j = 0; j < 26; j++)
        //     {
        //         int count = monitor.getVehicleCount(i, j);
        //         if (count > 0)
        //         {
        //             cout << "Road " << char(i + 'A') << " -> " << char(j + 'A')
        //                  << ": Vehicles = " << count << "\n";
        //         }
        //     }
        // }
        // cout << "--------------------------------------\n";
    }
    void drawNodes(sf::RenderWindow& window, sf::Font& font) {
        for (int i = 0; i < nodeCount; i++) {
            if (indexToNode[i] != '\0') {
                sf::CircleShape circle(20);  // Radius of 20
                circle.setFillColor(sf::Color::Green);
                Position pos = getNodePosition(indexToNode[i]);
                circle.setPosition(pos.x - 20, pos.y - 20);  // Centering the circle on the position
                window.draw(circle);

                sf::Text text;
                text.setFont(font);
                text.setString(std::string(1, indexToNode[i]));
                text.setCharacterSize(15);
                text.setFillColor(sf::Color::Black);
                text.setPosition(pos.x - 10, pos.y - 10);  // Centering the text
                window.draw(text);
            }
        }
    }

    void drawRoads(sf::RenderWindow& window) {
        for (int i = 0; i < 26; i++) {
            if (indexToNode[i] != '\0') {
                vertexNode* current = arr[i];
                while (current != nullptr) {
                    int destIndex = current->edgeNum;
                    Position startPos = getNodePosition(indexToNode[i]);
                    Position endPos = getNodePosition(indexToNode[destIndex]);

                    sf::Vertex line[] = {
                        sf::Vertex(sf::Vector2f(startPos.x, startPos.y), sf::Color::Black),
                        sf::Vertex(sf::Vector2f(endPos.x, endPos.y), sf::Color::Black) };
                    window.draw(line, 2, sf::Lines);

                    current = current->next;
                }
            }
        }
    }

    void drawVehicles(sf::RenderWindow& window) {
        for (int i = 0; i < vehicleCount; i++) {
            Vehicle& vehicle = vehicles[i];
            Position vehiclePos = getCurrentVehiclePosition(vehicle);  // Get interpolated position

            // Create a circle for vehicle representation
            sf::CircleShape circle(10);  // Vehicle radius: 10
            circle.setFillColor(sf::Color::Blue);  // Set the color of the circle
            circle.setPosition(vehiclePos.x - 10, vehiclePos.y - 10);  // Center circle on the vehicle position

            window.draw(circle);  // Draw the circle on the window
        }
    }
    void updateVehicles() {
        for (int i = 0; i < vehicleCount; i++) {
            vehicles[i].move(signalManage[vehicles[i].getCurrentPosition() - 'A'], i);  // Update position of each vehicle
        }
    }

    void drawGraph(sf::RenderWindow& window, sf::Font& font) {
        drawNodes(window, font);  // Draw nodes (intersections)
        drawRoads(window);        // Draw roads (edges between nodes)
        drawVehicles(window);     // Draw vehicles
    }

    void displayGraph() {
        sf::RenderWindow window(sf::VideoMode(800, 600), "Traffic Network");
        sf::Font font;
        if (!font.loadFromFile("arial.ttf")) {
            std::cerr << "Error loading font\n";
            return;
        }

        sf::Clock clock;
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();
            }

            Sleep(500);
            updateVehicles();  // Update vehicles' positions over time

            window.clear(sf::Color::White);  // Clear window to white

            drawGraph(window, font);  // Draw all elements: nodes, roads, vehicles
            window.display();  // Display everything on screen
        }
    }

    Position getCurrentVehiclePosition(Vehicle& v) {
        int currentPosition = v.getCurrentPosition();
        char* path = v.getPath();
        int currentTime = v.getCurrentTime();
        int totalTime = v.getTotalTime();
        int pathLength = v.getPathLength();
        if (currentPosition < pathLength - 1) {
            Position startPos = getNodePosition(path[currentPosition]);
            Position endPos = getNodePosition(path[currentPosition + 1]);
            float progress = static_cast<float>(currentTime) / totalTime; // Progress from start to end

            // Interpolate the position between nodes
            Position interpolatedPos = {
                startPos.x + progress * (endPos.x - startPos.x),
                startPos.y + progress * (endPos.y - startPos.y)
            };
            return interpolatedPos;
        }
        // If vehicle is at the last node, return the node position
        return getNodePosition(path[currentPosition]);
    }

    void mainMove()
    {
        for (int i = 0; i < vehicleCount; i++)
        {
            vehicles[i].move(signalManage[vehicles[i].getGoingToVertex() - 'A'], i);
        }


        for (int a = 0; a < 26; a++)
        {
            int vehicleNum = signalManage[a]->makeCarsMove();
            if (vehicleNum != -1)
            {
                vehicles[vehicleNum].moveToNextRoad(monitor);
                vehicles[vehicleNum].setNewTravelTimes(this->getTravelTime(vehicles[vehicleNum].CommingFrom(), vehicles[vehicleNum].GetGoingTo()));
            }
        }
    }

    void addRoadStatus(int startIndex, int endIndex, const string& status)
    {
        roadStatus[startIndex][endIndex] = status;
    }

    void displayGraphText()
    {
        cout << "------ City Traffic Network ------" << endl;

        for (int i = 0; i < 26; i++)
        {
            if (indexToNode[i] != '\0')
            {
                vertexNode* current = arr[i];
                cout << indexToNode[i] << " -> ";

                if (current == nullptr)
                {
                    cout << "No outgoing roads";
                }
                else
                {
                    while (current != nullptr)
                    {
                        int destIndex = current->edgeNum;
                        int weight = current->weight;
                        string status = roadStatus[i][destIndex];

                        cout << "(" << indexToNode[destIndex] << ", " << weight
                            << ", " << status << ")";

                        if (current->next != nullptr)
                        {
                            cout << " -> ";
                        }

                        current = current->next;
                    }
                }
                cout << endl;
            }
        }

        cout << "----------------------------------" << endl;
    }

    void displayTrafficSignalStatus()
    {
        cout << "Traffic Signal Status:" << endl;
        for (int i = 0; i < 26; i++)
        {
            if (indexToNode[i] != '\0')
            {
                cout << "Intersection " << indexToNode[i] << ": Green Time = " << greenTimes[i] << "s" << endl;
            }
        }
    }

    void displayRoadStatus()
    {
        cout << "Blocked Roads:" << endl;
        for (int i = 0; i < 26; i++)
        {
            for (int j = 0; j < 26; j++)
            {
                if (roadStatus[i][j] == "Blocked" || roadStatus[i][j] == "Under Repair")
                {
                    cout << char(i + 'A') << " to " << char(j + 'A') << " is  " << roadStatus[i][j] << endl;
                }
            }
        }
    }
    void reverse(char path[], int pathLength)
    {
        for (int i = 0; i < pathLength / 2; i++)
        {
            swap(path[i], path[pathLength - i - 1]);
        }
    }

    void dijkstra(char start, char end, char path[], int& pathLength)
    {
        int startIdx = start - 'A';
        int endIdx = end - 'A';
        int dist[26];
        int prev[26];
        bool visited[26] = { false };

        for (int i = 0; i < 26; i++)
        {
            dist[i] = INT_MAX;
            prev[i] = -1;
        }
        dist[startIdx] = 0;

        PriorityQueue pq;
        pq.push(startIdx, 0);

        while (!pq.isEmpty())
        {
            QueueNode node = pq.pop();
            int u = node.vertex;

            if (visited[u])
                continue;
            visited[u] = true;

            vertexNode* current = arr[u];
            while (current != nullptr)
            {
                int v = current->edgeNum;
                int weight = current->weight;


                if (roadStatus[u][v] == "Blocked" || roadStatus[u][v] == "Under Repair")
                {
                    current = current->next;
                    continue;
                }

                if (dist[u] + weight < dist[v])
                {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push(v, dist[v]);
                }
                current = current->next;
            }
        }

        pathLength = 0;
        for (int at = endIdx; at != -1; at = prev[at])
        {
            path[pathLength++] = at + 'A';
        }
        reverse(path, pathLength);

        if (path[0] != start)
        {
            pathLength = 0;
        }


        cout << "Path from " << start << " to " << end << ": ";
        for (int i = 0; i < pathLength; i++)
        {
            cout << path[i];
            if (i < pathLength - 1)
            {
                cout << " -> ";
            }
        }
        cout << endl;
    }
    int getEdgeWeight(int startIndex, int endIndex)
    {
        vertexNode* current = arr[startIndex];
        while (current != nullptr)
        {
            if (current->edgeNum == endIndex)
            {
                return current->weight;
            }
            current = current->next;
        }
        return INT_MAX;
    }
    int heuristic(char current, char goal, bool isEmergency)
    {

        int baseHeuristic = abs(current - goal);


        if (isEmergency)
        {
            return baseHeuristic / 2;
        }

        return baseHeuristic;
    }

    void aStarSearch(char start, char end, char path[], int& pathLength, bool isEmergency)
    {
        int startIdx = start - 'A';
        int endIdx = end - 'A';
        int dist[26];
        int prev[26];
        bool visited[26] = { false };


        for (int i = 0; i < 26; i++)
        {
            dist[i] = INT_MAX;
            prev[i] = -1;
        }
        dist[startIdx] = 0;

        PriorityQueue pq;
        pq.push(startIdx, 0);

        while (!pq.isEmpty())
        {
            QueueNode node = pq.pop();
            int u = node.vertex;

            if (visited[u])
                continue;
            visited[u] = true;

            if (u == endIdx)
                break;

            vertexNode* current = arr[u];
            while (current != nullptr)
            {
                int v = current->edgeNum;

                if (roadStatus[u][v] == "Blocked" || roadStatus[u][v] == "Under Repair")
                {
                    current = current->next;
                    continue;
                }


                int heuristicCost = heuristic(indexToNode[u], indexToNode[endIdx], isEmergency);


                if (dist[u] + heuristicCost < dist[v])
                {
                    dist[v] = dist[u] + heuristicCost;
                    prev[v] = u;
                    pq.push(v, dist[v]);
                }
                current = current->next;
            }
        }


        if (prev[endIdx] == -1)
        {
            pathLength = 0;
            return;
        }


        pathLength = 0;
        for (int at = endIdx; at != -1; at = prev[at])
        {
            path[pathLength++] = at + 'A';
        }
        reverse(path, pathLength);
    }

    void readGraphFromFile(const string& filename)
    {
        ifstream file(filename);
        string line;


        getline(file, line);

        while (getline(file, line))
        {
            stringstream ss(line);
            string intersection1, intersection2;
            int travelTime;

            if (getline(ss, intersection1, ',') && getline(ss, intersection2, ',') && ss >> travelTime)
            {
                this->addVertex(intersection1[0], intersection2[0], travelTime);
            }
        }
    }

    void readTrafficSignalsFromFile(const string& filename)
    {
        ifstream file(filename);
        string line;


        getline(file, line);

        while (getline(file, line))
        {
            stringstream ss(line);
            string intersection;
            int greenTime;

            if (getline(ss, intersection, ',') && ss >> greenTime)
            {
                this->addGreenTime(intersection[0], greenTime);
            }
        }
    }

    void readRoadStatusFromFile(const string& filename)
    {
        ifstream file(filename);
        string line;


        getline(file, line);

        while (getline(file, line))
        {
            stringstream ss(line);
            string intersection1, intersection2, status;


            if (getline(ss, intersection1, ',') && getline(ss, intersection2, ',') && getline(ss, status, ','))
            {

                int startIndex = intersection1[0] - 'A';
                int endIndex = intersection2[0] - 'A';


                this->addRoadStatus(startIndex, endIndex, status);
            }
        }
    }

    void readVehiclesFromFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cerr << "Error: Could not open file " << filename << endl;
            return;
        }
        string line;
        getline(file, line);
        this->vehicleCount = 0;
        while (getline(file, line))
        {
            stringstream ss(line);
            string vehicleID, start, end;
            if (getline(ss, vehicleID, ',') && getline(ss, start, ',') && getline(ss, end, ','))
            {
                char path[26];
                int pathLength;
                this->dijkstra(start[0], end[0], path, pathLength);
                if (pathLength > 0)
                {
                    this->vehicles[this->vehicleCount].initialize(vehicleID, start[0], end[0], path, pathLength);
                    this->vehicles[this->vehicleCount].setNewTravelTimes(this->getTravelTime(path[0], path[1]));
                    this->monitor.incrementVehicleCount(path[0] - 'A', path[1] - 'A');
                    cout << path[0] << "<>" << path[1];
                    cout << " Vehicle Added: " << vehicleID
                        << " (" << start << " -> " << end << "), Priority: " << " 3" << "\n";
                    this->vehicleCount++;
                }
                else
                {
                    cerr << "Error: No valid path found for vehicle " << vehicleID << endl;
                }
            }
        }
    }
    void readEmergencyVehiclesFromFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cerr << "Error: Could not open file " << filename << endl;
            return;
        }

        string line;
        getline(file, line);

        while (getline(file, line))
        {
            stringstream ss(line);
            string vehicleID, start, end, priorityString;
            int priority;

            if (getline(ss, vehicleID, ',') && getline(ss, start, ',') && getline(ss, end, ',') && getline(ss, priorityString, ','))
            {
                bool isEmergency = false;


                if (priorityString == "High")
                {
                    priority = 1;
                    isEmergency = true;
                }
                else if (priorityString == "Medium")
                {
                    priority = 2;
                    isEmergency = true;
                }
                else
                {
                    priority = 3;
                }

                int startIdx = start[0] - 'A';
                int endIdx = end[0] - 'A';

                char path[26];
                int pathLength;


                aStarSearch(start[0], end[0], path, pathLength, isEmergency);

                if (pathLength > 0)
                {

                    vehicles[vehicleCount].initialize(vehicleID, start[0], end[0], path, pathLength, priority);
                    vehicles[vehicleCount].setNewTravelTimes(getTravelTime(path[0], path[1]));
                    monitor.incrementVehicleCount(startIdx, endIdx);
                    cout << "Emergency Vehicle Added: " << vehicleID << " (" << start << " -> " << end << "), Priority: " << priority << "\n";
                    vehicleCount++;
                }
                else
                {
                    cerr << "Error: No valid path found for emergency vehicle " << vehicleID << endl;
                }
            }
        }

        file.close();
    }

    TrafficMonitor& getMonitor()
    {
        return this->monitor;
    }

};

void displayVehicleCounts(Graph& g)
{
    cout << "Real-time Vehicle Counts on Roads:" << endl;
    bool hasData = false;
    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 26; j++)
        {
            int count = g.getMonitor().getVehicleCount(i, j);
            if (count > 0)
            {
                hasData = true;
                cout << char(i + 'A') << " to " << char(j + 'A') << ": " << count << " vehicle(s)" << endl;
            }
        }
    }
    if (!hasData)
    {
        cout << "No active vehicles on roads." << endl;
    }
}

void displayMenu()
{
    cout << "City Traffic Network Operations:" << endl;
    cout << "0. Exit" << endl;
    cout << "1. Display City Traffic Network" << endl;
    cout << "2. Display Traffic Signal Status" << endl;
    cout << "3. Display Blocked Road Status" << endl;
    cout << "4. Display Vehicle Routes" << endl;
    cout << "5. Track Vehicle Movements" << endl;
    cout << "6. Display Vehicle Counts on Roads" << endl;
    cout << "7.Block roads" << endl;
}

void displayVehicleRoutes(Vehicle vehicles[], int vehicleCount)
{
    for (int i = 0; i < vehicleCount; i++)
    {
        cout << "Vehicle " << vehicles[i].vehicleID << " route: ";
        for (int j = 0; j < vehicles[i].pathLength; j++)
        {
            cout << vehicles[i].path[j];
            if (j < vehicles[i].pathLength - 1)
            {
                cout << " -> ";
            }
        }
        cout << endl;
    }
}

void moveByOneSecond(Graph& g)
{
    g.mainMove();
    g.display();
}
int main()
{
    Graph g;

    int choice;
    do
    {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            g.displayGraph();
            break;
        case 2:
            g.displayTrafficSignalStatus();
            break;
        case 3:
            g.displayRoadStatus();
            break;
        case 4:
            displayVehicleRoutes(g.vehicles, g.vehicleCount);
            break;
        case 5:
            moveByOneSecond(g);
            break;
        case 6:
            displayVehicleCounts(g);
            break;
        case 7:
        {
            char start, end;
            cout << "Enter the start intersection (e.g., A): ";
            cin >> start;
            cout << "Enter the end intersection (e.g., B): ";
            cin >> end;
            g.blockRoad(start, end);
            cout << "Please restart the simulation to apply changes." << endl;
            break;
        }
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
