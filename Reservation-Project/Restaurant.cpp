#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <stdexcept>
using namespace std;
class Restaurant {
    const string LAYOUT_FILE = "code/Reservation-Project/layout.txt";

public:
    map<string, vector<string>> readLayout() {
        map<string, vector<string>> layout;
        try {
          ifstream reader(LAYOUT_FILE);
          if (!reader) {
              throw runtime_error("File not found.");
          }
          string line;
    while (getline(reader, line)) {
      istringstream ss(line);
      string part;
      vector<string> parts;
      while (getline(ss, part, ',')) {
        parts.push_back(part);
      }
      layout[parts[0]] = {parts[1], parts[2]};
    }

        } catch (const exception &e) {
            cerr << e.what() << endl;
        }
        return layout;
    }

public:  
    void updateLayout(const map<string, vector<string>>& layout) {
        try {
          ofstream writer(LAYOUT_FILE);
          if (!writer) {
              throw runtime_error("File not found.");
          }
              for (const auto& entry : layout) {
              writer << entry.first << "," << entry.second[0] << "," << entry.second[1] << "\n";
          }
      } catch (const exception &e) {
          cerr << e.what() << endl;
      }
  }
    const string GUEST_FILE = "code/Reservation-Project/guest_info.txt";
    void addPartyToWaitlist(const string &name, int size, const string &contact) {
        try {
            ofstream writer(GUEST_FILE, ios::app);
            if (writer.is_open()) {
                writer << name << "," << size << "," << contact << "\n";
                writer.close();
            } else {
                throw ios_base::failure("Error opening file");
            }
        } catch (const exception &e) {
            cerr << e.what() << endl;
        }
    }
    vector<vector<string>> readWaitlist() {
        vector<vector<string>> waitlist;
        try {
            ifstream reader(GUEST_FILE);
            if (!reader.is_open()) {
                throw ios_base::failure("Error opening file");
            }
            string line;
            while (getline(reader, line)) {
                stringstream ss(line);
                vector<string> partyDetails;
                string detail;
                while (getline(ss, detail, ',')) {
                    partyDetails.push_back(detail);
                }
                waitlist.push_back(partyDetails);
            }
            reader.close();
        } catch (const exception &e) {
            cerr << e.what() << endl;
        }
        return waitlist;
    }
    void seatParty() {
        vector<vector<string>> waitlist = readWaitlist();
        map<string, vector<string>> layout = readLayout();

        if (waitlist.empty()) {
            cout << "The waitlist is empty." << endl;
            return;
        }
    
        auto iterator = waitlist.begin();
        while (iterator != waitlist.end()) {
          vector<string> party = *iterator;
          string partyName = party[0];
          int partySize = stoi(party[1]);
          for (auto& table : layout) {
            vector<string> tableDetails = table.second;
            int tableSize = stoi(tableDetails[0]);
            string tableOccupant = tableDetails[1];
            if (tableSize >= partySize && tableOccupant == "null") {
              // Seat the party at this table
              layout[table.first] = {to_string(tableSize), partyName};
              updateLayout(layout);
              // Remove the party from the waitlist
              iterator = waitlist.erase(iterator);
              updateWaitlist(waitlist);
              cout << "Seated party " << partyName << " at table " << table.first << endl;
              return;
            }
          }
          iterator++;
        }
        cout << "No suitable table available for any party on the waitlist." << endl;

    }
        void updateWaitlist(const vector<vector<string>>& waitlist) {
        try {
          ofstream writer(GUEST_FILE);
          for (const auto& party : waitlist) {
              writer << party[0] << "," << party[1] << "," << party[2] << "\n";
          }
          writer.close();
      } catch (const exception& e) {
          cerr << e.what() << endl;
      }
   }
       void clearTable(const std::string &tableNumber) {
        auto layout = readLayout();

        if (layout.find(tableNumber) != layout.end()) {
          auto& tableDetails = layout[tableNumber];
          tableDetails[1] = "null"; // Mark the table as unoccupied
          updateLayout(layout);
          cout << "Table " << tableNumber << " has been cleared." << endl;
        } else {
          cout << "Table " << tableNumber << " does not exist." << endl;
        }
    }
    vector<string> viewWaitlist() {
        auto waitlist = readWaitlist();
        vector<string> waitlistInfo;

        for (const auto& party : waitlist) {
            waitlistInfo.push_back("Party Name: " + party[0] + ", Size: " + party[1] + ", Contact: " + party[2]);
        }

        return waitlistInfo;
    }
        vector<string> viewOccupiedTables() {
        auto layout = readLayout();
        vector<string> occupiedTables;

        for (const auto& entry : layout) {
            const string& tableNumber = entry.first;
            const auto& tableDetails = entry.second;
            if (tableDetails[1] != "null") {
                occupiedTables.push_back("Table " + tableNumber + ": Occupied by " + tableDetails[1]);
            }
        }

        return occupiedTables;
    }

};
int main() {
    Restaurant r;

    // Add parties to the waitlist
    r.addPartyToWaitlist("Juanita", 3, "246810");
    r.addPartyToWaitlist("George", 5, "121416");

    // View the occupied tables
    cout << "Occupied Tables:" << endl;
    for (const auto& info : r.viewOccupiedTables()) {
        cout << info << endl;
    }

    // Clear a table
    cout << endl;
    r.clearTable("1");

    // Try to seat parties
    cout << endl;
    r.seatParty();
    r.seatParty();

    // View the updated waitlist and occupied tables
    cout << "\nUpdated Waitlist:" << endl;
    for (const auto& info : r.viewWaitlist()) {
        cout << info << endl;
    }

    cout << "\nUpdated Occupied Tables:" << endl;
    for (const auto& info : r.viewOccupiedTables()) {
        cout << info << endl;
    }

    return 0;
};