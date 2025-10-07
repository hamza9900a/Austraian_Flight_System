#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <iomanip>
#include <algorithm>
#include <set>

using namespace std;

struct Node{
    string city1;
    string city2;
    string passenger_trips;
    string aircraft_trips;
    string psg_ld_factor;
    string distance;
    string seats;
    string year;
    string month;
    Node* next = NULL;
    Node* prev = NULL;


};

Node* head = NULL;
Node* tail = NULL;

void Insert(string city1, string city2 ,string passenger_trips, string aircraft_trips, string psg_ld_factor ,string distance, string seats, string year, string month){
    Node* temp = new Node;
    temp->city1 = city1;
    temp->city2 = city2;
    temp->passenger_trips = passenger_trips;
    temp->aircraft_trips = aircraft_trips;
    temp->psg_ld_factor = psg_ld_factor;
    temp->distance = distance;
    temp->seats = seats;
    temp->year = year;
    temp->month = month;
    if(head == NULL)
        head = tail = temp;
    else{
        temp->prev = tail;
        tail->next = temp;
        tail = temp;
    }
}


void Print(){
    Node* temp = head;
    cout << " City1,City2,Passenger_Trips,Aircraft_Trips,Passenger_Load_Factor,Distance_GC_(km),Seats,Year, Month Num "<< endl;
    while(temp){
        cout << temp->city1 <<"\t";
        cout << temp->city2 <<"\t";
        cout << temp->passenger_trips <<"\t";
        cout << temp->aircraft_trips <<"\t";
        cout << temp->psg_ld_factor <<"\t";
        cout << temp->distance <<"\t";
        cout << temp->seats <<"\t";
        cout << temp->year <<"\t";
        cout << temp->month <<"\t";
        cout << endl;
        temp = temp->next;
        }
}



class Graph{
    unordered_map<string,list<pair<string,int>>> adjList;
    public:
    Graph() {} 

    void add_edge(string city1,string city2, int distance){
        adjList[city1].push_back(make_pair(city2,distance));
        adjList[city2].push_back(make_pair(city1,distance));

    }
    int num_vertices(){
        return adjList.size();
    }
    unordered_map<string,list<pair<string,int>>> getAdjList(){
        return adjList;
    }
};


Graph make_graph(string year,string month) {
    Graph g; 

    Node* temp = head;
    while (temp) {
        if (temp->year == year && temp->month == month) {
            g.add_edge(temp->city1, temp->city2, stoi(temp->distance));
        }
        temp = temp->next;
    }
    return g;
}

//utility function
int case_match(string s1, string s2) {
   //convert s1 and s2 into lower case strings
   transform(s1.begin(), s1.end(), s1.begin(), ::tolower);
   transform(s2.begin(), s2.end(), s2.begin(), ::tolower);
   if(s1.compare(s2) == 0)
      return 1; //The strings are same
   return 0; //not matched
}

//Option 1
void search_flight(string year, string city1, string city2) {
    bool found = false;
    Node* temp = head;
    cout << "City 1" << setw(15) << "City 2" << setw(20) << "Distance(km)"
         << setw(20) << "Passenger trips" << setw(25) << "Passenger Load Factor"
         << setw(10) << "Month" << setw(10) << "Year" << endl;

    while (temp) {
        if (temp->year == year && ((case_match(temp->city1,city1) && case_match(temp->city2,city2) || (case_match(temp->city1, city2) && case_match(temp->city2, city1))))) {
            cout  << temp->city1 << setw(15) << temp->city2 << setw(15) << temp->distance
                 << setw(15) << temp->passenger_trips << setw(20) << temp->psg_ld_factor
                 << setw(20) << temp->month << setw(10) << temp->year << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found) {
        cout << "No matching records found for the specified cities and year." << endl;
    }
}

//Option2
void total_trips_year(string year){
    Node* temp = head;
    int total =0;
    while(temp){
        if(temp->year == year)
            total += stoi(temp->passenger_trips);
        temp = temp->next;
    }
    if(total >0)
        cout << "\nTotal passenger trips for the year "<< year << " are: "<< total << endl;
    else
        cout << "\nInvalid year" << endl;
}

//Option3
void busiest_airport(string year){

    if(stoi(year) <1984 || stoi(year) > 2020){
        cout << "Invalid Year" << endl;
        return;
    }

    unordered_map<string,int> airports;
    Node* temp = head;
    while(temp){  //Storing trips for each airport
        if(temp->year == year){
            airports[temp->city1] += stoi(temp->aircraft_trips);
            airports[temp->city2] += stoi(temp->aircraft_trips);
        }
        temp = temp->next;
    }
    pair<string, int> maxAirport = make_pair("", INT_MIN);
    
    //Finding the busiest one
    for (const auto& pair : airports) {
        if (pair.second > maxAirport.second) {
            maxAirport = pair;
        }
    }
    cout << "Busiest airport was " << maxAirport.first << " with " << maxAirport.second << " flight in the year" << endl;

}

//Option4
void avg_load_factor(string year){
    if(stoi(year) <1984 || stoi(year) > 2020){
        cout << "Invalid Year" << endl;
        return;
    }
    Node* temp = head;
    double avgLoad = 0;
    int count = 0;
    while(temp){
        if(temp->year == year){
            avgLoad += stod(temp->psg_ld_factor);
            count++;
        }
        temp = temp->next;
    }
    avgLoad /= count;
    cout << "The average passenger load factor for the year " << year << " is: " << avgLoad <<"%"<< endl;
    cout << "The passenger load factor is the percentage of available seats filled by passengers" << endl; 
}

//Option 5
void find_direct_routes(string city, string year,string month){
    if(stoi(year) > 2020 || stoi(year) <1984 || stoi(month) >12 || stoi(month) <1){
        cout << "Invalid Input!!!!" << endl;
        return;
    }
    vector<Node*> cities;
    Node* temp = head;
    while(temp){
        if(temp->year == year && temp->month == month && (case_match(temp->city1,city) || case_match(temp->city2,city)))
            cities.push_back(temp);
        temp = temp->next;
    }
    if(!cities.empty()){
    cout << setw(20) << "City 1" << setw(20) << "City 2" << setw(20) << "Distance (KM)" << setw(20) << "Year "<< year << "\tMonth " << month << endl;
    for(auto it: cities){
        cout << setw(20) << it->city1 << setw(20) << it->city2 << setw(20) << it->distance << endl;
    }
    }
    else{
        cout << " No routes found from entered city!!" << endl;
    }
}

//Option 6
void most_common_routes(string year) {
    if (stoi(year) < 1984 || stoi(year) > 2020) {
        cout << "Invalid Year" << endl;
        return;
    }

    vector<vector<Node*>> routes(12);
    Node* temp = head;

    while (temp) {
        if (temp->year == year) {
            int month = stoi(temp->month) - 1; // Month index starts from 0
            routes[month].push_back(temp);
        }
        temp = temp->next;
    }

    for (int i = 0; i < 12; ++i) {
        sort(routes[i].begin(), routes[i].end(), [](const Node* a, const Node* b) {  //Lambda function to sort in descending order
            return stoi(a->aircraft_trips) > stoi(b->aircraft_trips);
        });

        cout << "Top 3 routes for month " << i + 1 << ":" << endl;
        int count = min(3, static_cast<int>(routes[i].size()));   //To prevent out of bounds error
        for (int j = 0; j < count; ++j) {
            cout << "Route: " << routes[i][j]->city1 << " - " << routes[i][j]->city2
                 << ", Trips: " << routes[i][j]->aircraft_trips << endl;
        }
        cout << endl;
    }
}

//Option 7
void total_distance(string year,string month){
    if(stoi(year) > 2020 || stoi(year) <1984 || stoi(month) >12 || stoi(month) <1){
        cout << "Invalid Input!!!!" << endl;
        return;
    }
    int total = 0;
    Node* temp = head;
    while(temp){
        if(temp->year == year && temp->month == month){
            total += stoi(temp->distance) * stoi(temp->aircraft_trips);
        }
        temp = temp->next;
    }
    cout << "The total distance by aircrafts in the year "<< year <<" month " << month << " : " << total << "km"<<endl;
}

//Option 8
void highest_seats_availability(string year,string month) {
    if(stoi(year) > 2020 || stoi(year) <1984 || stoi(month) >12 || stoi(month) <1){
        cout << "Invalid Input!!!!" << endl;
        return;
    }

    Node* temp = head;
    pair<string, int> maxSeats = make_pair("", INT_MIN);

    while (temp) {
        if (temp->year == year && temp->month == month) {
            int seats = stoi(temp->seats);
            if (seats > maxSeats.second) {
                maxSeats = make_pair(temp->city1 + " - " + temp->city2, seats);
            }
        }
        temp = temp->next;
    }

    cout << "Route with the highest seats availability in " << year << " month " << month << " : " << maxSeats.first << " with " << maxSeats.second << " seats" << endl;
}

//Option 9
void highest_lowest_activity(string year) {
    if (stoi(year) < 1984 || stoi(year) > 2020) {
        cout << "Invalid Year" << endl;
        return;
    }

    unordered_map<string, int> activityPerMonth;

    Node* temp = head;
    while (temp) {
        if (temp->year == year) {
            activityPerMonth[temp->month] += stoi(temp->passenger_trips);
        }
        temp = temp->next;
    }

    int maxActivity = INT_MIN;
    int minActivity = INT_MAX;
    string maxMonth, minMonth;

    for (const auto& entry : activityPerMonth) {
        if (entry.second > maxActivity) {
            maxActivity = entry.second;
            maxMonth = entry.first;
        }
        if (entry.second < minActivity) {
            minActivity = entry.second;
            minMonth = entry.first;
        }
    }

    cout << "Month with the highest activity in " << year << ": Month " << maxMonth << " with " << maxActivity << " passenger trips" << endl;
    cout << "Month with the lowest activity in " << year << ": Month " << minMonth << " with " << minActivity << " passenger trips" << endl;
}

//Option 10
unordered_set<string> retrieveUniqueCities(string year, string month) {
    unordered_set<string> uniqueCities;
    if(stoi(year) > 2020 || stoi(year) <1984 || stoi(month) >12 || stoi(month) <1){
        cout << "Invalid Input!!!!" << endl;
        return uniqueCities;
    }

    Node* temp = head;
    while (temp) {
        if(temp->year == year && temp->month == month){
            uniqueCities.insert(temp->city1);
            uniqueCities.insert(temp->city2);
        }
        temp = temp->next;
    }
    return uniqueCities;
   
}

//Option 11
void djikstra(string year, string month){
    unordered_set<string> uniqueCities =  retrieveUniqueCities(year,month);
    for (const string& city : uniqueCities) {
            cout << city << endl;
        }
    cout << "Select a source city from one of the above (PLS ENTER CAPITAL LETTERS ONLY)" << endl;
    string source;
    cin.ignore();
    getline(cin,source);
    Graph g = make_graph(year,month);
    unordered_map<string,list<pair<string,int>>> adjList = g.getAdjList();
    unordered_map<string,int> distance;
    for (const string& city : uniqueCities) {
        distance[city] = INT_MAX;
    }
    set<pair<int,string>> st;   //First part is the distance, second is the name of city
    distance[source] = 0;
    st.insert(make_pair(0,source));
    while(!st.empty()){
         //Fetch top node
            auto top = *(st.begin());
            int nodeDistance = top.first;
            string topCity = top.second;

            st.erase(st.begin()); //Erase the top of the set

            //traverse on neighbors
            for(auto neighbour: adjList[topCity]){
                //If new distance from current node to next node is smaller than the one stored, update it
                if(nodeDistance + neighbour.second < distance[neighbour.first]){
                    //find the old record in the set to remove it
                    auto record = st.find(make_pair(distance[neighbour.first],neighbour.first));

                    //If record found
                    if(record != st.end())
                        st.erase(record);
                    
                    distance[neighbour.first] = nodeDistance + neighbour.second;

                    //Push record into set
                    st.insert(make_pair(distance[neighbour.first],neighbour.first));
                    }
                }
    }
    cout << "Shortest distances from source city " << source << " to other cities:" << endl;
        for (const string &city : uniqueCities) {
            if (distance[city] != INT_MAX) {
                cout << "To " << city << ": " << distance[city] << " km" << endl;
            } else {
                cout << "No path to " << city << " from the source city." << endl;
            }
        }
}

//Option 12
void Prims(string year, string month){
    Graph g = make_graph(year,month);
    unordered_map<string,list<pair<string,int>>> adjList = g.getAdjList();
    unordered_map<string, int> key;
    unordered_map<string, bool> mst;
    unordered_map<string, string> parent;
    int totalWeight = 0;

    // Initializing distances and MST status for all nodes
    for (const auto& node : adjList) {
        key[node.first] = INT_MAX;
        mst[node.first] = false;
        parent[node.first] = "";
    }

    // Starting the algorithm from the first node
    key[adjList.begin()->first] = 0;  //Distance to itself is 0
    parent[adjList.begin()->first] = "-"; // No parent for the starting node

    for (int i = 0; i < adjList.size(); i++) { // Traverse the entire graph
        string u;
        int min = INT_MAX;

        // Finding the node with the minimum distance
        for (const auto& node : adjList) {
            if (!mst[node.first] && key[node.first] < min) {
                u = node.first;
                min = key[node.first];
            }
        }

        mst[u] = true; // Mark the node as visited
        totalWeight += key[u];

        // Check adjacent nodes of u
        for (const auto& neighbor : adjList[u]) {
            string v = neighbor.first; // Node
            int w = neighbor.second;  // Weight

            // If the node is unvisited and current distance from u to v is less than the one stored
            // then update it
            if (!mst[v] && w < key[v]) {
                parent[v] = u; // Its parent now becomes u
                key[v] = w;    // Its distance is updated to the shorter one from u to v
            }
        }
    }
    
    cout << "Minimum Spanning Tree (MST):" << endl;
    cout << left << setw(35) << "   Edge" << setw(10) << "Weight(km)" << endl;
    cout << endl;
    
    for (auto it = next(adjList.begin()); it != adjList.end(); ++it) {
    if (parent[it->first] != "") {
        cout << left << setw(35) << parent[it->first] + " - "  + it->first << setw(10) << key[it->first] << endl;
    }
    }

    cout << "\nTotal Weight of MST: " << totalWeight << " km" << endl;
   

}

int main(){
    ifstream fin;
    fin.open("flightdata.csv");
    string line, word;
    vector<string> lineData;
    int lines = 0;
    while (!fin.eof()) {
        getline(fin, line);
        stringstream s(line);
        int column = 0;
        string city1, city2 , passenger_trips,aircraft_trips,distance,year,month, psg_ld_factor,seats;
        while (getline(s, word, ',')) {
            // Check the column number and store the corresponding data
            if (column == 0) {
                city1= word;
            } else if (column == 1) {
                city2 = word;
            } else if (column == 3) {
                passenger_trips = word;
            }else if(column == 4){
                aircraft_trips = word;
            } else if (column == 5) {
                psg_ld_factor = word;
            }else if(column == 6){
                distance = word;
            }else if(column == 9){
                seats = word;
            } else if (column == 10){
                year = word;
            }else if(column == 11){
                month = word;
            }
            
            column++;
        }
        if (lines != 0) {
            Insert(city1, city2 , passenger_trips,aircraft_trips,psg_ld_factor,distance,seats,year,month);
        }
        lines++;
    }
        int choice = 0;
        do{
        cout << endl;
        cout << "\t\t\tWelcome to the Australian Domestic Flight Information System!" << endl;
        cout << "\n1.Search for Flights Between Cities"<<endl;
        cout << "2.Calculate Total Passenger Trips for a Year" <<endl;
        cout << "3.Find the Busiest Airport/City(Most aircraft trips)"<<endl;
        cout << "4.Calculate Average Passenger Load Factor"<<endl;
        cout << "5.Find Direct Flights from a City" << endl;
        cout << "6.Identify Most Common Flight Routes" << endl;
        cout << "7.Calculate Total Distance Traveled" << endl;
        cout << "8.Find Flights With Highest Seats Availability" << endl;
        cout << "9.Determine Months with Highest/Lowest Activity" << endl;
        cout << "10.Display all the cities" << endl;
        cout << "11.Find the shortest distance from a city to rest of the cities " << endl;
        cout << "12.Find the shortest connection between all routes (MST)" << endl;


        cout << "\n\t\t\tSelect one of the above options(0 to exit): ";

        cin >> choice;
        cout << endl;

        switch(choice){
            case 1:{
                string city1, city2, year;
                cout << "Enter the cities: "<< endl;
                cin >> city1 >> city2;
                cout << "Enter the year for which to retrieve data: " << endl;
                cin >> year;
                search_flight(year,city1,city2);
                break;  }
            case 2:{
                string year;
                cout << "Enter the year(1984-2020): " <<endl;
                cin >> year;
                total_trips_year(year);
                break;  }
            case 3:{
                string year;
                cout << "Enter the year(1984-2020): " <<endl;
                cin >> year;
                busiest_airport(year);
                break;  }
            case 4:{
                string year;
                cout << "Enter the year(1984-2020): " <<endl;
                cin >> year;
                avg_load_factor(year);
                break;  }
            case 5:{
                string year, month, city;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                cout << "Enter the city " << endl;
                cin >> city;
                find_direct_routes(city,year,month);
                break;
            }
            case 6:{
                string year;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                most_common_routes(year);
                break;
            }
            case 7: {
                string year, month;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                total_distance(year,month);
                break;   }
            case 8: {
                string year, month;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                highest_seats_availability(year,month);
                break;
            }
            case 9: {
                string year;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                highest_lowest_activity(year);
                break;

            }
            case 10: {
                string year, month;
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                unordered_set<string> uniqueCities =  retrieveUniqueCities(year,month);
                if(!uniqueCities.empty()){
                cout << "All available airports in the year "<< year << " Month "<< month << endl;
                for (const string& city : uniqueCities) {
                    cout << city << endl;
                }
                }
                break;
                
            }
            case 11:{
                string year,month;
                do{
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                }while(stoi(year)>2020 || stoi(year) < 1984 || stoi(month) <1 || stoi(month) >12);
                djikstra(year,month);
                break;

            }
            case 12:{
                string year,month;
                do{
                cout << "Enter the year (1984-2020)" << endl;
                cin >> year;
                cout << "Enter the month (1-12)" << endl;
                cin >> month;
                }while(stoi(year)>2020 || stoi(year) < 1984 || stoi(month) <1 || stoi(month) >12);
                Prims(year,month);
                break;
            }
            
            default:{
                if(choice !=0)
                cout << "Invalid choice, try again!" << endl;
                else
                cout << "Thank you for using our application, GOODBYE!!!" << endl;
                break;
                }
                    
        }
        }while(choice !=0);

        
    return 0;
}