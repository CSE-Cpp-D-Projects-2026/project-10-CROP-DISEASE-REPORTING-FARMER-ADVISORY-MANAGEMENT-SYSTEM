#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <memory>
#include <stdexcept>
#include <sstream>
using namespace std;

// 1. Utility functions
string input(string msg) {
    cout << msg;
    string s;
    getline(cin, s);
    return s;
}

int getInt(string msg) {
    while (true) {
        try {
            string s = input(msg);
            size_t pos;
            int n = stoi(s, &pos);
            if (pos == s.size()) return n;
        }
        catch (...) {}
        cout << "Invalid number!\n";
    }
}

double getDouble(string msg) {
    while (true) {
        try {
            string s = input(msg);
            size_t pos;
            double n = stod(s, &pos);
            if (pos == s.size() && n > 0) return n;
        }
        catch (...) {}
        cout << "Enter a valid positive value!\n";
    }
}

vector<string> split(string line) {
    vector<string> result;
    stringstream ss(line);
    string word;

    while (getline(ss, word, '|'))
        result.push_back(word);

    return result;
}

// 2. Template
template <class T>
T* searchRecord(vector<T>& records, int id) {
    for (auto& r : records)
        if (r.getId() == id)
            return &r;
    return nullptr;
}

// 3. Function template
template <class T>
void displayAll(const vector<T>& records) {
    for (const auto& r : records)
        r.display();
}

// 4. Person base class
class Person {
protected:
    string name, phone, location;

public:
    Person() {}

    Person(string n, string p, string l)
        : name(n), phone(p), location(l) {}

    virtual void display() const = 0;

    virtual ~Person() {}
};

// 5. Farmer class
class Farmer : public Person {
private:
    int id;
    string crop;
    double acreage;

public:
    Farmer() : id(0), acreage(0) {}

    Farmer(int i, string n, string p,
           string l, string c, double a)
        : Person(n, p, l) {
        id = i;
        crop = c;
        acreage = a;
    }

    int getId() const { return id; }

    string getCrop() const { return crop; }

    double getAcreage() const { return acreage; }

    void display() const override {
        cout << "\nFarmer ID: " << id
             << "\nName: " << name
             << "\nPhone: " << phone
             << "\nLocation: " << location
             << "\nCrop: " << crop
             << "\nAcreage: " << acreage << "\n";
    }

    // Friend function
    friend void farmerContact(const Farmer& f);

    string save() const {
        return to_string(id) + "|" + name + "|" +
               phone + "|" + location + "|" +
               crop + "|" + to_string(acreage);
    }

    static Farmer load(string line) {
        auto p = split(line);
        if (p.size() < 6)
            throw runtime_error("Invalid farmer data");

        return Farmer(stoi(p[0]), p[1], p[2],
                      p[3], p[4], stod(p[5]));
    }
};

void farmerContact(const Farmer& f) {
    cout << "Contact: " << f.phone << endl;
}

// 6. Officer class
class Officer : public Person {
private:
    int id;
    string specialization;

public:
    Officer() : id(0) {}

    Officer(int i, string n, string p,
            string l, string s)
        : Person(n, p, l) {
        id = i;
        specialization = s;
    }

    int getId() const { return id; }

    void display() const override {
        cout << "\nOfficer ID: " << id
             << "\nName: " << name
             << "\nPhone: " << phone
             << "\nLocation: " << location
             << "\nSpecialization: " << specialization
             << endl;
    }

    string save() const {
        return to_string(id) + "|" + name + "|" +
               phone + "|" + location + "|" +
               specialization;
    }

    static Officer load(string line) {
        auto p = split(line);
        if (p.size() < 5)
            throw runtime_error("Invalid officer data");

        return Officer(stoi(p[0]), p[1],
                       p[2], p[3], p[4]);
    }
};

// 7. Disease class
class Disease {
private:
    int id;
    string name, crop, symptoms, severity;

public:
    Disease() : id(0) {}

    Disease(int i, string n, string c,
            string s, string se) {
        id = i;
        name = n;
        crop = c;
        symptoms = s;
        severity = se;
    }

    int getId() const { return id; }

    string getSeverity() const { return severity; }

    void display() const {
        cout << "\nDisease ID: " << id
             << "\nName: " << name
             << "\nCrop: " << crop
             << "\nSymptoms: " << symptoms
             << "\nSeverity: " << severity << endl;
    }

    // Operator overloading
    bool operator<(const Disease& d) const {
        map<string, int> rank = {
            {"Low", 1}, {"Medium", 2}, {"High", 3}
        };
        return rank.at(severity) < rank.at(d.severity);
    }

    string save() const {
        return to_string(id) + "|" + name + "|" +
               crop + "|" + symptoms + "|" + severity;
    }

    static Disease load(string line) {
        auto p = split(line);
        if (p.size() < 5)
            throw runtime_error("Invalid disease data");

        return Disease(stoi(p[0]), p[1], p[2],
                       p[3], p[4]);
    }
};

// 8. Observation structure
struct Observation {
    int id, farmerId, diseaseId;
    string date, stage, symptoms, notes;
    double area;

    void display() const {
        cout << "\nObservation ID: " << id
             << "\nFarmer ID: " << farmerId
             << "\nDisease ID: " << diseaseId
             << "\nDate: " << date
             << "\nCrop Stage: " << stage
             << "\nAffected Area: " << area
             << "\nSymptoms: " << symptoms
             << "\nNotes: " << notes << endl;
    }

    string save() const {
        return to_string(id) + "|" +
               to_string(farmerId) + "|" +
               to_string(diseaseId) + "|" +
               date + "|" + stage + "|" +
               to_string(area) + "|" +
               symptoms + "|" + notes;
    }

    static Observation load(string line) {
        auto p = split(line);
        if (p.size() < 8)
            throw runtime_error("Invalid observation data");

        return {
            stoi(p[0]), stoi(p[1]), stoi(p[2]),
            p[3], p[4], p[6], p[7], stod(p[5])
        };
    }
};

// 9. Advisory structure
struct Advisory {
    int id, diseaseId;
    string preventive, cultural, referral;

    void display() const {
        cout << "\nAdvisory ID: " << id
             << "\nDisease ID: " << diseaseId
             << "\nPreventive: " << preventive
             << "\nCultural: " << cultural
             << "\nReferral: " << referral << endl;
    }

    string save() const {
        return to_string(id) + "|" +
               to_string(diseaseId) + "|" +
               preventive + "|" + cultural + "|" + referral;
    }

    static Advisory load(string line) {
        auto p = split(line);
        if (p.size() < 5)
            throw runtime_error("Invalid advisory data");

        return {stoi(p[0]), stoi(p[1]),
                p[2], p[3], p[4]};
    }
};

// 10. Follow-up structure
struct FollowUp {
    int id, observationId, officerId;
    string date, status;

    void display() const {
        cout << "\nFollow-up ID: " << id
             << "\nObservation ID: " << observationId
             << "\nOfficer ID: " << officerId
             << "\nDate: " << date
             << "\nStatus: " << status << endl;
    }

    string save() const {
        return to_string(id) + "|" +
               to_string(observationId) + "|" +
               to_string(officerId) + "|" +
               date + "|" + status;
    }

    static FollowUp load(string line) {
        auto p = split(line);
        if (p.size() < 5)
            throw runtime_error("Invalid follow-up data");

        return {stoi(p[0]), stoi(p[1]), stoi(p[2]),
                p[3], p[4]};
    }
};

// 11. Main system class
class CropSystem {
private:
    vector<Farmer> farmers;
    vector<Disease> diseases;
    vector<Officer> officers;
    vector<Observation> observations;
    vector<Advisory> advisories;
    vector<FollowUp> followups;

    int nextFarmer = 1;
    int nextDisease = 1;
    int nextOfficer = 1;
    int nextObservation = 1;
    int nextAdvisory = 1;
    int nextFollowUp = 1;

    void addFarmer() {
        string n = input("Farmer name: ");
        string p = input("Phone: ");
        string l = input("Location: ");
        string c = input("Crop: ");
        double a = getDouble("Acreage: ");

        if (n.empty() || p.empty() ||
            l.empty() || c.empty())
            throw invalid_argument("Mandatory fields cannot be blank");

        for (const auto& f : farmers)
            if (f.getId() == nextFarmer)
                throw invalid_argument("Duplicate ID");

        unique_ptr<Farmer> f(
            new Farmer(nextFarmer++, n, p, l, c, a)
        );

        farmers.push_back(*f);
        cout << "Farmer registered successfully!\n";
    }

    void searchFarmer() {
        int id = getInt("Enter Farmer ID: ");

        Farmer* f = searchRecord(farmers, id);

        if (f)
            f->display();
        else
            cout << "Farmer not found!\n";
    }

    void addDisease() {
        string n = input("Disease name: ");
        string c = input("Crop: ");
        string s = input("Symptoms: ");
        string se = input("Severity (Low/Medium/High): ");

        if (n.empty() || c.empty() || s.empty())
            throw invalid_argument("Required field missing");

        if (se != "Low" && se != "Medium" && se != "High")
            throw invalid_argument("Invalid severity");

        diseases.emplace_back(nextDisease++, n, c, s, se);

        cout << "Disease added successfully!\n";
    }

    void addOfficer() {
        string n = input("Officer name: ");
        string p = input("Phone: ");
        string l = input("Location: ");
        string s = input("Specialization: ");

        if (n.empty() || p.empty() || l.empty() || s.empty())
            throw invalid_argument("All fields are required");

        officers.emplace_back(nextOfficer++, n, p, l, s);

        cout << "Officer registered successfully!\n";
    }

    void addObservation() {
        int fid = getInt("Farmer ID: ");
        int did = getInt("Disease ID: ");

        Farmer* f = searchRecord(farmers, fid);
        Disease* d = searchRecord(diseases, did);

        if (!f || !d)
            throw invalid_argument("Unknown farmer or disease ID");

        string date = input("Date: ");
        string stage = input("Crop stage: ");
        double area = getDouble("Affected area: ");

        if (date.empty() || stage.empty())
            throw invalid_argument("Mandatory field missing");

        if (area > f->getAcreage())
            throw invalid_argument("Affected area exceeds farm acreage");

        string sy = input("Symptoms: ");
        string notes = input("Notes: ");

        observations.push_back({
            nextObservation++, fid, did,
            date, stage, sy, notes, area
        });

        cout << "Observation recorded successfully!\n";
    }

    void addAdvisory() {
        int did = getInt("Disease ID: ");

        if (!searchRecord(diseases, did))
            throw invalid_argument("Disease not found");

        string p = input("Preventive guidance: ");
        string c = input("Cultural guidance: ");
        string r = input("Referral recommendation: ");

        if (p.empty() || c.empty() || r.empty())
            throw invalid_argument("All advisory fields are required");

        advisories.push_back({
            nextAdvisory++, did, p, c, r
        });

        cout << "Advisory saved successfully!\n";
    }

    void assignOfficer() {
        int rid = getInt("Observation ID: ");
        int oid = getInt("Officer ID: ");

        bool reportFound = false;

        for (auto& r : observations)
            if (r.id == rid)
                reportFound = true;

        if (!reportFound || !searchRecord(officers, oid))
            throw invalid_argument("Unknown related record");

        string date = input("Visit date: ");

        if (date.empty())
            throw invalid_argument("Visit date is required");

        followups.push_back({
            nextFollowUp++, rid, oid, date, "Pending"
        });

        cout << "Officer assigned successfully!\n";
    }

    void updateStatus() {
        int id = getInt("Follow-up ID: ");

        for (auto& f : followups) {
            if (f.id == id) {
                cout << "1. Pending\n2. Completed\n3. Overdue\n";

                int c = getInt("Select status: ");

                if (c < 1 || c > 3)
                    throw invalid_argument("Invalid status");

                f.status = (c == 1 ? "Pending" :
                           c == 2 ? "Completed" : "Overdue");

                cout << "Status updated!\n";
                return;
            }
        }

        cout << "Follow-up not found!\n";
    }

    // Recursion
    int pendingCount(int index = 0) const {
        if (index == (int)followups.size())
            return 0;

        return (followups[index].status == "Pending")
               + pendingCount(index + 1);
    }

    void generateReport() {
        cout << "\n========== SYSTEM REPORT ==========\n";

        cout << "Total Farmers: " << farmers.size() << endl;
        cout << "Total Diseases: " << diseases.size() << endl;
        cout << "Total Officers: " << officers.size() << endl;
        cout << "Total Observations: " << observations.size() << endl;
        cout << "Total Advisories: " << advisories.size() << endl;
        cout << "Pending Follow-ups: " << pendingCount() << endl;

        // Map and set
        map<string, int> cropCount;
        set<string> uniqueCrops;

        for (auto& f : farmers) {
            cropCount[f.getCrop()]++;
            uniqueCrops.insert(f.getCrop());
        }

        cout << "\nCrop-wise farmer count:\n";

        for (auto& item : cropCount)
            cout << item.first << " : " << item.second << endl;

        cout << "Unique crops: " << uniqueCrops.size() << endl;

        // Function pointer
        void (*reportFunction)(int) = [](int n) {
            cout << "Total recorded observations: " << n << endl;
        };

        reportFunction((int)observations.size());

        // Queue and stack
        queue<int> pendingQueue;
        stack<int> history;

        for (auto& f : followups) {
            if (f.status == "Pending")
                pendingQueue.push(f.id);

            history.push(f.id);
        }

        cout << "Pending IDs: ";

        while (!pendingQueue.empty()) {
            cout << pendingQueue.front() << " ";
            pendingQueue.pop();
        }

        cout << "\nFollow-up history (latest first): ";

        while (!history.empty()) {
            cout << history.top() << " ";
            history.pop();
        }

        cout << endl;
    }

    void searchObservations() {
        int id = getInt("Enter Farmer ID: ");
        bool found = false;

        for (auto& o : observations) {
            if (o.farmerId == id) {
                o.display();
                found = true;
            }
        }

        if (!found)
            cout << "No matching observations!\n";
    }

    void sortDiseases() {
        sort(diseases.begin(), diseases.end());

        cout << "\nDiseases sorted by severity:\n";
        displayAll(diseases);
    }

    void processRequests() {
        queue<int> requests;

        int n = getInt("Number of requests: ");

        if (n < 0 || n > 100)
            throw invalid_argument("Enter between 0 and 100");

        for (int i = 0; i < n; i++)
            requests.push(getInt("Enter request ID: "));

        cout << "Processing requests:\n";

        while (!requests.empty()) {
            cout << "Request ID: " << requests.front() << endl;
            requests.pop();
        }
    }

    void displayPolymorphism() {
        cout << "\n--- Farmer Details ---\n";

        for (const auto& f : farmers) {
            const Person* p = &f;
            p->display();
        }

        cout << "\n--- Officer Details ---\n";

        for (const auto& o : officers) {
            const Person* p = &o;
            p->display();
        }
    }

    // File handling
    template <class T>
    void saveFile(string filename, const vector<T>& records) {
        ofstream file(filename);

        if (!file)
            throw runtime_error("File writing failed: " + filename);

        for (const auto& r : records)
            file << r.save() << '\n';

        file.close();
    }

    void saveAll() {
        saveFile("farmers.txt", farmers);
        saveFile("diseases.txt", diseases);
        saveFile("officers.txt", officers);
        saveFile("observations.txt", observations);
        saveFile("advisories.txt", advisories);
        saveFile("followups.txt", followups);

        cout << "All records saved successfully!\n";
    }

    template <class T>
    void loadFile(string filename, vector<T>& records,
                  int& nextIdValue) {
        ifstream file(filename);

        if (!file)
            return;

        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            try {
                T record = T::load(line);
                nextIdValue = max(nextIdValue, record.getId() + 1);
                records.push_back(record);
            }
            catch (const exception& e) {
                cout << "Invalid record skipped: " << e.what() << endl;
            }
        }
    }

    void loadAll() {
        loadFile("farmers.txt", farmers, nextFarmer);
        loadFile("diseases.txt", diseases, nextDisease);
        loadFile("officers.txt", officers, nextOfficer);

        // Other records are loaded separately because
        // their IDs are stored in structures.
        loadStructures("observations.txt", observations,
                       nextObservation);
        loadStructures("advisories.txt", advisories,
                       nextAdvisory);
        loadStructures("followups.txt", followups,
                       nextFollowUp);
    }

    template <class T>
    void loadStructures(string filename, vector<T>& records,
                        int& nextIdValue) {
        ifstream file(filename);
        if (!file) return;

        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            try {
                T r = T::load(line);
                nextIdValue = max(nextIdValue, r.id + 1);
                records.push_back(r);
            }
            catch (const exception& e) {
                cout << "Invalid record skipped: " << e.what() << endl;
            }
        }
    }

public:
    CropSystem() {
        loadAll();
    }

    void menu() {
        while (true) {
            cout << "\n====================================\n";
            cout << " CROP DISEASE REPORTING SYSTEM\n";
            cout << "====================================\n";

            cout << "1. Register Farmer\n";
            cout << "2. Display Farmers\n";
            cout << "3. Search Farmer\n";
            cout << "4. Add Disease\n";
            cout << "5. Display / Sort Diseases\n";
            cout << "6. Register Officer\n";
            cout << "7. Add Observation Report\n";
            cout << "8. Add Advisory\n";
            cout << "9. Assign Officer\n";
            cout << "10. Update Follow-up Status\n";
            cout << "11. Display Follow-ups\n";
            cout << "12. Search Observations\n";
            cout << "13. Generate Reports\n";
            cout << "14. Process Multiple Requests\n";
            cout << "15. Display People\n";
            cout << "16. Save Records\n";
            cout << "0. Save and Exit\n";

            int choice = getInt("Enter your choice: ");

            try {
                switch (choice) {
                    case 1:
                        addFarmer();
                        break;

                    case 2:
                        displayAll(farmers);
                        break;

                    case 3:
                        searchFarmer();
                        break;

                    case 4:
                        addDisease();
                        break;

                    case 5:
                        sortDiseases();
                        break;

                    case 6:
                        addOfficer();
                        break;

                    case 7:
                        addObservation();
                        break;

                    case 8:
                        addAdvisory();
                        break;

                    case 9:
                        assignOfficer();
                        break;

                    case 10:
                        updateStatus();
                        break;

                    case 11:
                        displayAll(followups);
                        break;

                    case 12:
                        searchObservations();
                        break;

                    case 13:
                        generateReport();
                        break;

                    case 14:
                        processRequests();
                        break;

                    case 15:
                        displayPolymorphism();
                        break;

                    case 16:
                        saveAll();
                        break;

                    case 0:
                        saveAll();
                        cout << "Thank you!\n";
                        return;

                    default:
                        cout << "Invalid menu option!\n";
                }
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }
        }
    }
};

// Main function
int main() {
    try {
        CropSystem system;
        system.menu();
    }
    catch (const exception& e) {
        cout << "Application error: " << e.what() << endl;
    }

    return 0;
}