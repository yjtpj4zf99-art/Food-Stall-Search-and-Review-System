#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <limits>
#include <iomanip>
#include <thread>
#include <chrono>
#include <map>
#include <fstream>
#include <conio.h>
#include <stdlib.h>
#include <unordered_set>
#define _USE_MATH_DEFINES

using namespace std;

// Forward Decleration
struct FoodStall;
struct Review;

// Function Prototypes
void loadFoodStalls();
void loadReviews();
void loadUsers();
int usermain();
void loginMenu();
string masked_input();
bool loginAdmin();
bool loginUser();
void registerUser();
void deleteUser();
void saveAllUsers();
void displayAdminMenu();
void verifyAddFS();
void saveFoodStalls();
void deleteFS();
void displayUserMenu();
void addfsinfo();
void displayPriceRangeInfo();
string getPriceRangeSymbols(int priceRange);
vector<FoodStall> searchStalls(const vector<FoodStall>& stalls,
    const vector<string>& preferredCuisines,
    int minPopularity, int maxPriceRange); 
vector<string> selectCuisines(const vector<string>& availableCuisines); 
int getValidChoice(int min, int max, const string& prompt);
void displayStall(const FoodStall& stall);
void displayAllStalls();
void reviewMenu();
void addReview();
void displayReviews();
void saveReviews();
string toLowerCase(string str);
void clearScreen();
 
// Create a structure variable for Food Stalls
struct FoodStall {
    int id = 0;
    string name;
    string address;
    vector<pair<string, double>> menu;
    string operatingHours;
    string restDay;
    vector<string> cuisines;
    int numfsitem;
    string fsitem[10];
    int popularity;
    int priceRange;
    bool isVerified = true; // Default to true for backward compatibility
};

// Create a structure variable for Food Stall Menu Item
struct MenuItem {
    string name;
    double price;
};

// Create a structure variable for Food Stall Review
struct Review {
    string username;
    string name;
    int rating;
    string comment;
};


map<string, string> users; 
const string FILENAME = "users.txt";

vector<FoodStall> fsList;
const string FS_FILENAME = "foodstalls.txt";

vector<Review> reviews; 
const string REVIEW = "reviews.txt";

static int nextFSId = 1;

// Function to open and read food stall text file
void loadFoodStalls() {
    fsList.clear(); // Clear existing data
    ifstream file(FS_FILENAME);
    if (!file) {
        cout << "Note: No existing food stall data found.\n";
        return;
    }

    string line;
    FoodStall fs;
    while (file >> fs.id) { // Read ID directly
        file.ignore(); // Skip newline after ID
        getline(file, fs.name);
        getline(file, fs.address);
        getline(file, fs.operatingHours);
        getline(file, fs.restDay);

        // Read menu items
        int numItems;
        file >> numItems;
        file.ignore();
        fs.menu.clear();
        for (int i = 0; i < numItems; ++i) {
            string itemName;
            double price;
            getline(file, itemName);
            file >> price;
            file.ignore();
            fs.menu.push_back({ itemName, price });
        }

        // Read popularity and price range
        file >> fs.popularity >> fs.priceRange;
        file.ignore();

        // Read cuisines
        int numCuisines;
        file >> numCuisines;
        file.ignore();
        fs.cuisines.clear();
        for (int i = 0; i < numCuisines; ++i) {
            getline(file, line);
            fs.cuisines.push_back(line);
        }

        // Read verification status
        getline(file, line);
        fs.isVerified = (line == "1");

        // Skip separator "----"
        getline(file, line);

        fsList.push_back(fs); // Add to global list
    }
    int maxId = 0;
    for (auto& s : fsList)
        maxId = max(maxId, s.id);
    nextFSId = maxId + 1;

    unordered_set<int> seen;
    for (auto& fs : fsList) {
        if (seen.count(fs.id)) {
            fs.id = nextFSId++;
        }
        seen.insert(fs.id);
    }
}

// Function to open and read food stall review text file
void loadReviews() {
    reviews.clear();
    ifstream file("reviews.txt");

    Review temp;
    while (getline(file, temp.username) && getline(file, temp.name) && (file >> temp.rating)) {
        file.ignore();
        getline(file, temp.comment);

        string emptyLine;
        getline(file, emptyLine);
        reviews.push_back(temp);
    }
}

// Function to open and read username and password text file
static void loadUsers() {
    users.clear();
    ifstream file(FILENAME);

    string user, pass;
    while (file >> user >> pass) {
        users[user] = pass;
    }
}

// Function to let user to login, register, delete account or exit program
static int usermain() {
    cout << "\t**************************\n"; 
    cout << "\t* Welcome to Food Finder *\n"; 
    cout << "\t**************************\n"; 
    loadUsers();
    int choice;

    while (true) {

        cout << "\n\t1. Login\n\t2. Register\n\t3. Delete Account\n\t4. Exit\n\nChoose: "; 
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "User not found!\n";
            continue;
        }

        switch (choice) {
        case 1:
            loginMenu();
            int loginchoice;
            cin >> loginchoice;
            if (loginchoice == 1) {
                if (loginUser()) {
                    return 1;
                }
            }
            else if (loginchoice == 2) {
                if (loginAdmin()) {
                    return 2;
                }
            }
            else {
                cout << "Invalid choice!";
            }
            break;
        case 2: registerUser(); break;
        case 3: deleteUser(); break;
        case 4:
            cout << "Exiting...\n";
            cout << "See You again!";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}

// Function to display login option
static void loginMenu() {
    cout << "\t====== LOG IN ======\n"; 
    cout << "\t= <1> User         =\n"; 
    cout << "\t= <2> Admin        =\n"; 
    cout << "\t====================\n"; 
    cout << "\nChoose <1> or <2>: ";
}

// Function for password encryption
static string masked_input() {
    string Minput;
    char input;
    cout << "Enter password: ";
    while ((input = _getch()) != 13) { // Continue until Enter is pressed
        if (input == 8) { // Handle backspace
            if (!Minput.empty()) {
                Minput.pop_back();
                cout << "\b \b"; // Move cursor back, erase character, move back again
            }
        }
        else {
            Minput.push_back(input);
            cout << '*'; // Print asterisk instead of clearing screen
        }
    }
    cout << endl; // Move to new line after password entry
    return Minput;
}

// Function to log in as Admin
static bool loginAdmin() {
  
    string admin = "admin";
    string adminpass = masked_input();
 
    if (users.count(admin) && users[admin] == adminpass) {
        cout << "Login successful!\n";
        return true;
    }
    else {
        cout << "Incorrect Password!\n";
        return false;
    }
}

// Function to log in as User
static bool loginUser() {
    string user;
    cout << "Username: ";
    cin >> user;
    string pass = masked_input();

    if (users.count(user) && users[user] == pass) {
        cout << "Login successful!\n";
        saveAllUsers();
        displayUserMenu(); 
        return true;
    }
    else if (users.count(user) && users[user] == "") {
        cout << "Account exists but no password set. Please register first.\n";
        return false; // Added
    }
    else if (users.count(user) && users[user] != pass) {
        cout << "Incorrect password!\n";
        return false; // Explicitly return false
    }
    else {
        cout << "Invalid login!\n";
        cout << "Please register first.\n";
        return false;
    }
}

// Function to register New Users
static void registerUser() {
    string user, pass;
    cout << "New username: ";
    cin >> user;

    if (users.count(user)) {
        cout << "Username taken!\n";
        return;
    }

    cout << "New password: ";
    cin >> pass;
    users[user] = pass;
    saveAllUsers();
    cout << "Registered!\n";
}

// Function to delete existing User Account
static void deleteUser() {
    string user, pass;
    cout << "Enter username to delete: ";
    cin >> user;
    cout << "Enter password: ";
    cin >> pass;

    if (users.count(user) && users[user] == pass) {
        users.erase(user);
        saveAllUsers();
        cout << "Account deleted!\n";
    }
    else {
        cout << "Invalid account!\n";
    }
}

// Function to save All Users
static void saveAllUsers() {
    ofstream file(FILENAME);//save and write data to file
    if (!file) {
        cout << "Error: Could not save changes to file!\n";
        return;
    }
    for (const auto& user_pair : users) {
        file << user_pair.first << " " << user_pair.second << "\n";
    }
}

// Function to display Admin Menu
static void displayAdminMenu() {
    cout << "\t======= Admin Main Menu =======\n"; 
    cout << "\t= 1. Verify Add Food Stall    =\n"; 
    cout << "\t= 2. Delete Food Stall        =\n"; 
    cout << "\t= 0. Exit                     =\n"; 
    cout << "\t===============================\n"; 
}

// Function to verify food stall added by Users
static void verifyAddFS() {
    vector<FoodStall*> pendingStalls;
    // Collect unverified stalls
    for (auto& stall : fsList) {
        if (!stall.isVerified) {
            pendingStalls.push_back(&stall);
        }
    }

    if (pendingStalls.empty()) {
        cout << "No pending stalls to verify.\n";
        return;
    }

    // Display pending stalls
    cout << "====== Pending Food Stalls ======\n";
    for (size_t i = 0; i < pendingStalls.size(); i++) {
        cout << "\n[" << (i + 1) << "]\n";
        displayStall(*pendingStalls[i]);
        cout << "---------------------------------\n";
    }

    // Admin selection
    int choice = getValidChoice(0, pendingStalls.size(),
        "Select a stall to verify (0 to cancel): ");
    if (choice == 0) return;

    // Approve the stall
    pendingStalls[choice - 1]->isVerified = true;
    saveFoodStalls();
    cout << "Stall verified and published!\n";
}

// Function to delete Food Stalls
static void deleteFS() {
    if (fsList.empty()) {
        cout << "No stalls to delete!\n";
        return;
    }

    // Display all stalls
    cout << "=== List of Food Stalls ===\n";
    for (const auto& stall : fsList) {
        cout << "ID: " << stall.id << " | Name: " << stall.name << "\n";
    }

    // Get stall ID to delete
    int targetId = getValidChoice(0, INT_MAX, "Enter ID of stall to delete (0 to cancel): ");
    if (targetId == 0) return;

    // Find and erase stall
    auto it = find_if(fsList.begin(), fsList.end(),
        [targetId](const FoodStall& s) { return s.id == targetId; });

    if (it != fsList.end()) {
        fsList.erase(it);
        saveFoodStalls();
        cout << "Stall deleted successfully!\n";
    }
    else {
        cout << "Stall not found!\n";
    }
}

// Function to save all Food Stalls
static void saveFoodStalls() {
    ofstream file(FS_FILENAME);
    if (!file) {
        cout << "Error: Could not save food stalls!\n";
        return;
    }

    for (const auto& fs : fsList) {
        // Write basic fields
        file << fs.id << '\n'
            << fs.name << '\n'
            << fs.address << '\n'
            << fs.operatingHours << '\n'
            << fs.restDay << '\n';

        // Write menu items
        file << fs.menu.size() << '\n';
        for (const auto& item : fs.menu) {
            file << item.first << '\n' << item.second << '\n';
        }

        // Write popularity, price range, and cuisines
        file << fs.popularity << '\n'
            << fs.priceRange << '\n'
            << fs.cuisines.size() << '\n';
        for (const auto& cuisine : fs.cuisines) {
            file << cuisine << '\n';
        }

        // Write verification status and separator
        file << (fs.isVerified ? "1" : "0") << '\n'
            << "----\n";
    }
}

// Function to display User Main Menu
void displayUserMenu() {
    cout << "\t======= User Main Menu ========\n";
    cout << "\t= 1. Search Food Stalls       =\n"; 
    cout << "\t= 2. Display All Food Stalls  =\n"; 
    cout << "\t= 3. Add Food Stall           =\n"; 
    cout << "\t= 4. Review System            =\n";  
    cout << "\t= 0. Exit                     =\n"; 
    cout << "\t===============================\n"; 
}

// Function to add New Food Stall
static void addfsinfo() {
    FoodStall newfs;
    newfs.isVerified = false;
    newfs.id = nextFSId++;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "** Enter The Details of Food Stall **\n" << endl;
    cout << "---------------------------------------\n";
    cout << "Name: ";
    getline(cin, newfs.name);

    // Check for duplicate (case-insensitive)
    string lowerNewName = toLowerCase(newfs.name);
    for (const auto& existing : fsList) {
        if (toLowerCase(existing.name) == lowerNewName) {
            cout << "Error: A food stall named '" << existing.name << "' already exists.\n";
            return;
        }
    }

    string address;
    while (true) {
        cout << "Address: ";
        getline(cin, address);
        // Remove leading and trailing whitespace
        address.erase(0, address.find_first_not_of(" \t\n\r"));
        address.erase(address.find_last_not_of(" \t\n\r") + 1);
        if (address.empty()) {
            cout << "Address cannot be empty!\n";
            continue;
        }
        break;
    }
    newfs.address = address;
    // Extract street number from address and use a lambda function to extract the street number
    auto extractStreetNumber = [](const string& addr)-> string {
        string number;
        // Validate numeric input
        bool foundDigit = false;
        for (char c : addr) {
            if (isdigit(c)) {
                number += c;
                foundDigit = true;
            }
            else if (foundDigit) {
                break; // Stop at the first non-digit after finding a digit
            }
        }
        return number.empty() ? "0" : number;// Default to "0" if none
        };
    string streetNumber = extractStreetNumber(address);

    cout << "Working Hours (e.g. 11am-6pm): ";
    getline(cin, newfs.operatingHours);

    cout << "Rest Day (e.g. Wednesday/None): ";
    getline(cin, newfs.restDay);

    cout << "Enter the Number of Food Items Available (1-10): ";
    int numItems;
    cin >> numItems;
    cin.ignore();

    for (int j = 0; j < numItems; j++) {
        string itemName;
        double price;
        cout << "Food Item #" << j + 1 << " Name: ";
        getline(cin, itemName);
        cout << "Price: RM ";
        cin >> price;
        cin.ignore();
        newfs.menu.push_back({ itemName, price });
    }
    while (true) {
        cout << "********************************\n";
        cout << "*** Enter price range (1-4): ***\n";
        cout << "*** 1. RM1-RM5 (Budget)      ***\n";
        cout << "*** 2. RM6-RM15 (Moderate)   ***\n";
        cout << "*** 3. RM16-RM30 (Expensive) ***\n";
        cout << "*** 4. RM30+ (Premium)       ***\n";
        cout << "********************************\n";
        cout << "Enter your choice: ";
        if (!(cin >> newfs.priceRange) || newfs.priceRange < 1 || newfs.priceRange > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter 1 - 4.";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
        }
    }

    while (true) {
        cout << "Enter popularity (1-10): ";
        if (cin >> newfs.popularity) {
            if (newfs.popularity >= 1 && newfs.popularity <= 10) break;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter 1 - 10.\n";
    }
    cin.ignore();
    while (true) {
        cout << "Enter Cuisines:  ";
        string cuisine;
        getline(cin, cuisine);
        cuisine.erase(0, cuisine.find_first_not_of(" \t\n\r"));
        cuisine.erase(cuisine.find_last_not_of(" \t\n\r") + 1);
        if (cuisine.empty()) {
            cout << "Cuisines cannot be empty!\n";
            continue;
        }
        bool isNumeric = true;
        for (char c : cuisine) {
            if (!isdigit(c)) {
                isNumeric = false;
                break;
            }
        }
        if (isNumeric) {
            cout << "Invalid cuisine name. Please enter a descriptive name, not a number.\n";
            continue;
        }
        newfs.cuisines.push_back(cuisine);
        cout << "Add another cuisine? (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore();
        if (choice != 'y' && choice != 'Y') break;

    }
    fsList.push_back(newfs);
    saveFoodStalls();
    cout << "\nFood stall added and sent for admin verification!\n";
}

// Function to display price range information
void displayPriceRangeInfo() {
    cout << "\n=== Price Range Guide ===\n";
    cout << "1. RM1-RM5    - Budget meals\n";
    cout << "2. RM6-RM15   - Average restaurant prices\n";
    cout << "3. RM16-RM30  - Higher-end options\n";
    cout << "4. RM30+      - Premium dining\n";
    cout << "=========================\n";
}

// Function to get Price Range Indicators
string getPriceRangeSymbols(int priceRange) {
    switch (priceRange) {
    case 1: return "RM1-RM5 (Budget)";
    case 2: return "RM6-RM15 (Moderate)";
    case 3: return "RM16-RM30 (Expensive)";
    case 4: return "RM30+ (Premium)";
    default: return "Unknown";
    }
}

// Function to search food stalls based on criteria
vector<FoodStall> searchStalls(const vector<FoodStall>& stalls,
    const vector<string>& preferredCuisines,
    int minPopularity, int maxPriceRange) {
    vector<FoodStall> results;
    for (const auto& stall : stalls) {
        // Skip unverified stalls first
        if (!stall.isVerified) continue;

        // Existing filter conditions
        if (stall.popularity < minPopularity) continue;
        if (stall.priceRange > maxPriceRange) continue;

        // Cuisine matching logic
        if (!preferredCuisines.empty()) {
            bool hasPreferred = false;
            for (const auto& cuisine : preferredCuisines) {
                if (find(stall.cuisines.begin(), stall.cuisines.end(), cuisine) != stall.cuisines.end()) {
                    hasPreferred = true;
                    break;
                }
            }
            if (!hasPreferred) continue;
        }
        results.push_back(stall);
    }
    return results;
}

// Function to get user's food stall preference
int getValidChoice(int min, int max, const string& prompt) {
    int choice;
    while (true) {
        cout << prompt;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between " << min << " and " << max << ".\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice >= min && choice <= max) {
            return choice;
        }

        cout << "Invalid choice. Please enter a number between " << min << " and " << max << ".\n";
    }
}

// Function to let user select cuisine(s) of choice
vector<string> selectCuisines(const vector<string>& availableCuisines) {
    vector<string> selected;
    if (availableCuisines.empty()) {
        cout << "No cuisines available for selection.\n";
        return selected;
    }

    cout << "\n=== Cuisine Selection ===\n";
    cout << "Select cuisines (enter numbers, 0 to finish):\n";
    for (size_t i = 0; i < availableCuisines.size(); i++) {
        cout << i + 1 << ". " << availableCuisines[i] << "\n";
    }

    while (true) {
        int choice = getValidChoice(0, availableCuisines.size(),
            "Enter choice (0 to finish): ");

        if (choice == 0) {
            if (selected.empty()) {
                cout << "Select at least one cuisine or press 0 again to cancel.\n";
                continue;
            }
            break;
        }

        string cuisine = availableCuisines[choice - 1];
        if (find(selected.begin(), selected.end(), cuisine) == selected.end()) {
            selected.push_back(cuisine);
            cout << "Added: " << cuisine << "\n";
        }
        else {
            cout << cuisine << " is already selected.\n";
        }
    }

    return selected;
}

// Function to display food stall based on criteria
void displayStall(const FoodStall& stall) {
    cout << "\n****** Food Stall Details ******\n";
    cout << "ID: " << stall.id << "\n";
    cout << "Name: " << stall.name << "\n";
    cout << "Address: " << stall.address << "\n";
    cout << "\nOperating Hours: " << stall.operatingHours << "\n";
    cout << "Rest Day: " << stall.restDay << "\n";
    cout << "Price Range: " << getPriceRangeSymbols(stall.priceRange) << "\n";
    cout << "\nPopularity: " << string(stall.popularity, '*') << " (" << stall.popularity << "/10)\n";
    cout << "Cuisines: ";
    for (size_t j = 0; j < stall.cuisines.size(); j++) {
        cout << stall.cuisines[j];
        if (j != stall.cuisines.size() - 1) cout << ", ";
    }
    cout << "\n";

    cout << "\n------Menu Items (Prices in RM): ------\n";
    for (const auto& item : stall.menu) {
        cout << "- " << item.first << ": RM " << fixed << setprecision(2) << item.second << "\n";
    }
}

// Function to display All Food STall
void displayAllStalls() {
    if (fsList.empty()) {
        cout << "No food stalls available.\n";
        return;
    }
    bool found = false;
    for (const auto& stall : fsList) {
        if (stall.isVerified) { // Only show verified stalls
            displayStall(stall);
            cout << "--------------------------------------\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No verified food stalls available.\n";
    }
}

// Function to display User Review Menu
void reviewMenu() {
    int choice;
    while (true) {
        cout << "\t======REVIEW MENU======\n";
        cout << "\t=  1.Add Review       =\n";
        cout << "\t=  2.View Reviews     =\n";
        cout << "\t=  3.Back             =\n";
        cout << "\t=======================\n";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice!\n\n";
            continue;
        }

        switch (choice) {
        case 1: addReview(); break;
        case 2: displayReviews(); break;
        case 3: return;
        default:
            cout << "Invalid choice!\n\n";
        }
    }
}

// Function to add new review of a foodstall
void addReview() {
    Review newReview;

    cout << "Enter username: ";
    cin >> newReview.username;

    // Validate stall name
    string inputName;
    bool exists = false;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Enter food stall name to review: ";
        getline(cin, inputName);
        string lowerInput = toLowerCase(inputName);
        exists = false;
        for (const auto& fs : fsList) {
            if (toLowerCase(fs.name) == lowerInput) {
                exists = true;
                newReview.name = fs.name;
                break;
            }
        }
        if (!exists) {
            cout << "Error: No food stall named '" << inputName << "' found. Please try again.\n";
        }
    } while (!exists);

    while (true) {
        cout << "Enter rating (1-5): ";
        cin >> newReview.rating;

        if (cin.fail() || newReview.rating < 1 || newReview.rating > 5) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid rating! Please enter 1-5\n\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    cout << "Enter your comment: ";
    getline(cin, newReview.comment); // Read entire line of the comment

    reviews.push_back(newReview);
    saveReviews();
    cout << "Review added successfully!\n";
}

// Function to display all reviews made by all users
void displayReviews() {
    if (reviews.empty()) {
        cout << "No reviews!\n";
        return;
    }
    else {
        cout << "\n==FOOD STALL REVIEWS==\n";
        for (const Review& r : reviews) {
            cout << "\nStall: " << r.name << endl;
            cout << "User: " << r.username << endl;
            cout << "Rating: " << r.rating << "/5" << endl;
            cout << "Comment: " << r.comment << endl;
            cout << "------------------------------\n";
        }
    }
}

// Function to save all reviews made by all users
void saveReviews() {
    ofstream file("reviews.txt");
    if (!file) {
        cout << "Error: Could not save review!\n";
        return;
    }
    for (const Review& r : reviews) {
        file << r.username << "\n" << r.name << "\n" << r.rating << "\n" << r.comment << "\n" << endl;
    }
}

// Function to change to lowercase
string toLowerCase(string str) {
    for (char& c : str) {
        c = tolower(c);
    }
    return str;
}

// Function to clear screen
void clearScreen() {
    system("clear || cls");
}

// Main function
int main() {
    loadUsers();
    loadFoodStalls();
    loadReviews();

    while (true) { // Outer loop to restart login process
        int userChoice = usermain();
        if (userChoice == 0) { // Exit entire program
            cout << "Exiting...\n";
            return 0;
        }

        bool stayInRole = true;
        while (stayInRole) {
            clearScreen();
            if (userChoice == 2) { // Admin flow
                displayAdminMenu();
                int choice;
                cout << "\nEnter your choice: ";
                cin >> choice;

                switch (choice) {
                case 1: // Admin verify 
                    verifyAddFS();
                    break;
                case 2:
                    deleteFS();
                    break;
                case 0: // Exit to main login
                    stayInRole = false;
                    break;
                default:
                    cout << "Invalid choice!\n";
                }
            }
            else if (userChoice == 1) { // User flow
                displayUserMenu();
                cout << "\nEnter your choice: ";
                int choice;
                cin >> choice;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input! Please enter a number.\n";
                    continue;
                }
                switch (choice) {
                case 1: {
                    vector<string> availableCuisines;
                    for (const auto& stall : fsList) {
                        for (const auto& cuisine : stall.cuisines) {
                            if (find(availableCuisines.begin(), availableCuisines.end(), cuisine) == availableCuisines.end()) {
                                availableCuisines.push_back(cuisine);
                            }
                        }
                    }
                    vector<string> selectedCuisines = selectCuisines(availableCuisines);
                    int minPopularity = getValidChoice(1, 10, "Minimum popularity (1-10): ");
                    int maxPriceRange = getValidChoice(1, 4, "Maximum price range (1-4): ");
                    vector<FoodStall> results = searchStalls(fsList, selectedCuisines, minPopularity, maxPriceRange);
                    if (results.empty()) {
                        cout << "No stalls found matching your criteria.\n";
                    }
                    else {
                        cout << "\n===== Search Results =====\n";
                        for (const auto& stall : results) {
                            displayStall(stall);
                        }
                    }

                    cout << "\nPress Enter to continue...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                    break;
                }
                case 2:
                    cout << "\n===== All Food Stalls =====\n";
                    displayAllStalls(); // Corrected: Call once, not in a loop
                    cout << "\nPress Enter to continue...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                    break;
                case 3:
                    cout << "\n===== Add Food Stall =====\n";
                    addfsinfo();
                    cout << "\nPress Enter to continue...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                    break;
                case 4:
                    reviewMenu();
                    break;
                case 0:
                    cout << "Exiting...\n";
                    return 0;
                default:
                    cout << "Invalid choice!\n";
                }
            }
        }
        return 0;
    }
}






