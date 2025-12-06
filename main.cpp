#include <iostream>
#include <fstream>
using namespace std;

// ---------------START OF: CUSTOM EXCEPTIONS--------------- //
// AI generated custom exceptions for better error handling
class InvalidCredentialsException : public exception {
public:
    const char* what() const throw() {
        return "Invalid credentials provided!";
    }
};

class UserAlreadyExistsException : public exception {
public:
    const char* what() const throw() {
        return "User already exists!";
    }
};

class FileException : public exception {
public:
    const char* what() const throw() {
        return "File operation failed!";
    }
};
// ---------------END OF: CUSTOM EXCEPTIONS--------------- //

// ---------------START OF: CLASS DEFINITIONS--------------- //
class LoginAttempt {
private:
    int attempts;
    const int MAX_ATTEMPTS;
    
public:
    LoginAttempt() : attempts(0), MAX_ATTEMPTS(3) {}
    
    int GetAttempts() const { return attempts; }
    int GetMaxAttempts() const { return MAX_ATTEMPTS; }
    void IncrementAttempt() { attempts++; }
    void ResetAttempts() { attempts = 0; }
    bool IsLocked() const { return attempts >= MAX_ATTEMPTS; }
};

class EventAttendee {
private:
    string* attendeeName;
    string* eventName;
    
public:
    EventAttendee() {
        attendeeName = new string();
        eventName = new string();
    }
    
    EventAttendee(string attendee, string event) {
        attendeeName = new string(attendee);
        eventName = new string(event);
    }
    
    ~EventAttendee() {
        delete attendeeName;
        delete eventName;
    }
    
    string GetAttendee() const { return *attendeeName; }
    string GetEvent() const { return *eventName; }
};

class User {
protected:
    string* username;
    string* password;
    const string USER_TYPE;
    LoginAttempt loginTracker; 
    static int totalUsers;
    
    friend class AdminHelper;
    
public:
    User() : USER_TYPE("User") {
        username = new string();
        password = new string();
        totalUsers++;
    }
    
    User(string user, string pass, string type) : USER_TYPE(type) {
        username = new string(user);
        password = new string(Encrypt(pass));
        totalUsers++;
    }
    
    User(const User& other) : USER_TYPE(other.USER_TYPE), loginTracker(other.loginTracker) {
        username = new string(*other.username);
        password = new string(*other.password);
    }
    
    User& operator=(const User& other) {
        if (this != &other) {
            delete username;
            delete password;
            username = new string(*other.username);
            password = new string(*other.password);
        }
        return *this;
    }

    virtual ~User() {
        delete username;
        delete password;
        totalUsers--;
    }
    
    static int GetTotalUsers() {
        return totalUsers;
    }
    
    string Encrypt(const string text) const {
        string encrypted = text;
        for (char &c : encrypted)
            c += 3;
        return encrypted;
    }

    string Decrypt(const string text) const {
        string decrypted = text;
        for (char &c : decrypted)
            c -= 3;
        return decrypted;
    }
    
    string GetUsername() const {
        return (username != nullptr) ? *username : "";
    }
    
    string GetPassword() const {
        return (password != nullptr) ? *password : "";
    }
    
    const string GetUserType() const {
        return USER_TYPE;
    }
    
    LoginAttempt* GetLoginTracker() {
        return &loginTracker;
    }
    
    bool operator==(const User& other) const {
        return (username != nullptr && other.username != nullptr) ? 
               (*username == *other.username) : false;
    }
    
    bool operator!=(const User& other) const {
        return !(*this == other);
    }

    virtual void RegisterUser() = 0;
    virtual bool LoginUser() = 0;
};

int User::totalUsers = 0;

class Admin : public User {
public:
    Admin() : User("", "", "Admin") {}
    Admin(string user, string pass) : User(user, pass, "Admin") {}

    void RegisterUser() override {
    	cout << "------------" << "Register" << "------------" << endl;
        cout << "Enter new admin username: ";
        string input;
        cin >> input;
        *username = input;
        
        ifstream fin("admins.txt");
	    string u, p;
	
	    while (fin >> u >> p) {
	        if (u == *username) {
	            try {
	                throw UserAlreadyExistsException();
	            } catch (UserAlreadyExistsException& e) {
	                cout << "Error: " << e.what() << "\n";
	                fin.close();
	                return RegisterUser();
	            }
	        }
	    }
	    fin.close();
    
        cout << "Enter password: ";
        string pass;
        cin >> pass;
        *password = Encrypt(pass);

        ofstream file("admins.txt", ios::app);
        file << *username << " " << *password << endl;
        file.close();

        cout << "Admin registered successfully!\n";
    }

    bool LoginUser() override {
    	cout << "------------" << "Login" << "------------" << endl;
        
        if (this->GetLoginTracker()->IsLocked()) {
            cout << "Account locked! Too many failed attempts.\n";
            return false;
        }
        
        string user, pass;
        cout << "Enter username: ";
        cin >> user;
        cout << "Enter password: ";
        cin >> pass;

        ifstream file("admins.txt");
        string u, p;
        bool found = false;
        
        try {
            while (file >> u >> p) {
                if (u == user && Decrypt(p) == pass) {
                    cout << "Login successful!\n";
                    found = true;
                    this->GetLoginTracker()->ResetAttempts();
                    break;
                }
            }
        } catch (...) {
            try {
                throw FileException();
            } catch (FileException& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        file.close();

        if (!found) {
            try {
                this->GetLoginTracker()->IncrementAttempt();
                throw InvalidCredentialsException();
            } catch (InvalidCredentialsException& e) {
                cout << e.what() << "\n";
            }
        }

        return found;
    }
};

class Organizer : public User {
private:
    string* organizationName;
    
public:
    Organizer() : User("", "", "Organizer") {
        organizationName = new string();
    }
    
    Organizer(string user, string pass) : User(user, pass, "Organizer") {
        organizationName = new string();
    }
    
    ~Organizer() {
        delete organizationName;
    }

    void RegisterUser() override {
        cout << "------------" << "Register" << "------------" << endl;
        cout << "Enter new organizer username: ";
        string input;
        cin >> input;
        *username = input;

        ifstream fin("organizers.txt");
        string u, p;

        while (fin >> u >> p) {
            if (u == *username) {
                try {
                    throw UserAlreadyExistsException();
                } catch (UserAlreadyExistsException& e) {
                    cout << "Error: " << e.what() << "\n";
                    fin.close();
                    return RegisterUser();
                }
            }
        }
        fin.close();

        cout << "Enter password: ";
        string pass;
        cin >> pass;
        *password = Encrypt(pass);

        ofstream file("organizers.txt", ios::app);
        file << *username << " " << *password << endl;
        file.close();

        cout << "Organizer registered successfully!\n";
    }

    bool LoginUser() override {
        cout << "------------" << "Login" << "------------" << endl;
        
        if (this->GetLoginTracker()->IsLocked()) {
            cout << "Account locked! Too many failed attempts.\n";
            return false;
        }
        
        string user, pass;
        cout << "Enter username: ";
        cin >> user;
        cout << "Enter password: ";
        cin >> pass;

        ifstream file("organizers.txt");
        string u, p;
        bool found = false;

        try {
            while (file >> u >> p) {
                if (u == user && Decrypt(p) == pass) {
                    cout << "Login successful!\n";
                    found = true;
                    this->GetLoginTracker()->ResetAttempts();
                    break;
                }
            }
        } catch (...) {
            try {
                throw FileException();
            } catch (FileException& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        file.close();

        if (!found) {
            try {
                this->GetLoginTracker()->IncrementAttempt();
                throw InvalidCredentialsException();
            } catch (InvalidCredentialsException& e) {
                cout << e.what() << "\n";
            }
        }

        return found;
    }
};

class Attendee : public User {
private:
    EventAttendee* registeredEvents;
    
public:
    Attendee() : User("", "", "Attendee") {
        registeredEvents = nullptr;
    }
    
    Attendee(string user, string pass) : User(user, pass, "Attendee") {
        registeredEvents = nullptr;
    }
    
    ~Attendee() {
        if (registeredEvents != nullptr) {
            delete registeredEvents;
        }
    }

    void RegisterUser() override {
        cout << "------------" << "Register" << "------------" << endl;
        cout << "Enter new attendee username: ";
        string input;
        cin >> input;
        *username = input;

        ifstream fin("attendees.txt");
        string u, p;

        while (fin >> u >> p) {
            if (u == *username) {
                try {
                    throw UserAlreadyExistsException();
                } catch (UserAlreadyExistsException& e) {
                    cout << "Error: " << e.what() << "\n";
                    fin.close();
                    return RegisterUser();
                }
            }
        }
        fin.close();

        cout << "Enter password: ";
        string pass;
        cin >> pass;
        *password = Encrypt(pass);

        ofstream file("attendees.txt", ios::app);
        file << *username << " " << *password << endl;
        file.close();

        cout << "Attendee registered successfully!\n";
    }

    bool LoginUser() override {
        cout << "------------" << "Login" << "------------" << endl;
        
        if (this->GetLoginTracker()->IsLocked()) {
            cout << "Account locked! Too many failed attempts.\n";
            return false;
        }
        
        string user, pass;
        cout << "Enter username: ";
        cin >> user;
        cout << "Enter password: ";
        cin >> pass;

        ifstream file("attendees.txt");
        string u, p;
        bool found = false;

        try {
            while (file >> u >> p) {
                if (u == user && Decrypt(p) == pass) {
                    cout << "Login successful!\n";
                    found = true;
                    this->GetLoginTracker()->ResetAttempts();
                    break;
                }
            }
        } catch (...) {
            try {
                throw FileException();
            } catch (FileException& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        file.close();

        if (!found) {
            try {
                this->GetLoginTracker()->IncrementAttempt();
                throw InvalidCredentialsException();
            } catch (InvalidCredentialsException& e) {
                cout << e.what() << "\n";
            }
        }

        return found;
    }
};

class Event {
private:
    string eventName;
    string eventDate;
    string eventVenue;
    
public:
    Event() {}
    Event(string name, string date = "Unknown", string venue = "Unknown") 
        : eventName(name), eventDate(date), eventVenue(venue) {}

    void SetName(string name) { eventName = name; }
    void SetDate(string date) { eventDate = date; }
    void SetVenue(string venue) { eventVenue = venue; }

    string GetName() const { return eventName; }
    string GetDate() const { return eventDate; }
    string GetVenue() const { return eventVenue; }

    void SaveToFile() {
        ofstream file("events.txt", ios::app);
        file << eventName << " " << eventDate << " " << eventVenue << endl;
        file.close();
    }
};

class AdminHelper {
public:
    static bool VerifyAdminExists(User* admin) {
        if (admin != nullptr && admin->USER_TYPE == "Admin") {
            return true;
        }
        return false;
    }
    
    static string DisplayUserInfo(const User& user) {
        string info = "User: " + user.GetUsername() + ", Type: " + user.GetUserType();
        return info;
    }
};
// ---------------END OF: CLASS DEFINITIONS--------------- //

// ---------------START OF: FORWARD CALLINGS--------------- //
// Admin functions
void AdminLoginMenu();
void LoginAsAdmin();
void RegisterAsAdmin();
void AdminPanel();
void ManageUsersMenu();
void AddUser();
void DeleteUser();
void EditUser();
void ManageEventsMenu();
void AddEvent();
void EditEvent();
void DeleteEvent();
void ReportsMenu();
void UserReports();
void EventReports();
void ViewEventsOrganizerPanel();
void ViewEventsAttendeePanel();

// Organizer functions
void OrganizerLoginMenu();
void LoginAsOrganizer();
void RegisterAsOrganizer();
void OrganizerPanel();

// Attendee functions
void AttendeeLoginMenu();
void LoginAsAttendee();
void RegisterAsAttendee();
void AttendeePanel();
// ---------------END OF: FORWARD CALLINGS--------------- //

// ---------------START OF: FUNCTION DEFINITIONS--------------- //
// Welcome Message display function to avoid redundancy
void WelcomeMessage() {
	cout << "------------" << "Welcome to AA Event Managers" << "------------" << endl;
}

// Panel Welcome Message display function to avoid redundancy
void PanelWelcome(string type) {
	cout << "------------" << "Welcome to AA " << type << " Panel!" << "------------" << endl;
}

// Main Menu function, all functions will be called from here
void MainMenu() {
	int choice;
	bool flag = true;
    WelcomeMessage();

    while (flag == true) {
        cout << "\nChoose an option from below: " << endl;
        cout << "1. Admin Panel" << endl;
        cout << "2. Organizer Panel" << endl;
        cout << "3. Attendee Panel" << endl;
        cout << "0. Exit Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program. Total users created: " << User::GetTotalUsers() << endl;
            break;
        } 
        else if (choice == 1) {
            flag = false;
            system("cls");
            AdminLoginMenu();
        } 
        else if (choice == 2) {
            flag = false;
            system("cls");
            OrganizerLoginMenu();
        } 
        else if (choice == 3) {
            flag = false;
            system("cls");
            AttendeeLoginMenu();
        } 
        else {
            cout << "Invalid choice! Please enter 0, 1, 2, or 3.\n";
        }
    }
}

// Admin Menu function
void AdminLoginMenu() {
	int choice;
	bool flag = true;

    while (flag) {
        cout << "\n" << "------------" << "Login Menu" << "------------" << endl;
        cout << "1. Login as Admin" << endl;
        cout << "2. Register as Admin" << endl;
        cout << "3. Go Back" << endl;
        cout << "0. Exit Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program." << endl;
            break;
        } 
        else if (choice == 1) {
            // Admin Login
            flag = false;
            system("cls");
            LoginAsAdmin();
        } 
        else if (choice == 2) {
            // Admin Registration
            flag = false;
            system("cls");
            RegisterAsAdmin();
        } 
        else if (choice == 3) {
            // Main Menu
            flag = false;
            system("cls");
            MainMenu();
        } 
        else {
            cout << "Invalid choice! Please enter 0, 1, 2, or 3.\n";
        }
    }
}

// Login and validation for Admin
void LoginAsAdmin() {
    Admin* admin = new Admin();

    if (admin->LoginUser()) {
        system("cls");
        AdminPanel();
    } 
    else {
        cout << "Login failed! Returning to Login Menu...\n";
        system("pause");
        system("cls");
        AdminLoginMenu();
    }
    
    delete admin;
}

// Registration for Admin
void RegisterAsAdmin() {
    Admin* admin = new Admin();
    admin->RegisterUser();
    system("cls");

    while (true) {
        if (admin->LoginUser()) {
            system("cls");
            AdminPanel();
            break;
        } 
        else {
            cout << "Login failed! Try again.\n";
        }
    }
    
    delete admin;
}

// Admin Panel display function
void AdminPanel() {
	int choice;
	bool flag = true;
	
	while (flag) {
	    PanelWelcome("Admin");
	    cout << "Choose an option from below:" << endl;
	    cout << "1. Manage Users\n2. Manage Events\n3. Check Reports\n4. Logout\n0. Exit Program" << endl;
	    cout << "Enter your choice: ";	    
	    cin >> choice;
	
	    if (choice == 0) {
	        cout << "Logging you out and exiting program..." << endl;
	        flag = false;
	    }
	    else if (choice == 1) {
	        system("cls");
	        flag = false;
	        ManageUsersMenu();
	    }
	    else if (choice == 2) {
	        system("cls");
	        flag = false;
	        ManageEventsMenu();
	    }
	    else if (choice == 3) {
	        system("cls");
	        flag = false;
	        ReportsMenu();
	    }
	    else if (choice == 4) {
	        system("cls");
	        AdminLoginMenu();
	        flag = false;
	    }
	    else {
	        cout << "Invalid choice! Try again.\n";
	        system("pause");
	        system("cls");
	    }
	}
}

// Manage Users Menu
void ManageUsersMenu() {
	int choice;
	bool flag = true;
	
	while (flag) {
		cout << "------------" << "User Management" << "------------" << endl;
		cout << "Choose an option from below:" << endl;
		cout << "1. Add User\n2. Delete User\n3. Edit User\n4. Go Back\n0. Exit Program\n";
		cout << "Enter your choice: ";
		cin >> choice;
		
		if (choice == 1) {
			system("cls");
            AddUser();
            flag = false;
        }
        else if (choice == 2) {
            system("cls");
            DeleteUser();
            flag = false;
        }
        else if (choice == 3) {
            system("cls");
            EditUser();
            system("pause");
            flag = false;
        }
        else if (choice == 4) {
            system("cls");
            AdminPanel();
            flag = false;
        }
        else if (choice == 0) {
            cout << "Logging you out and exiting program..." << endl;
	        flag = false;
        }
        else {
            cout << "Invalid choice! Try again.\n";
            system("pause");
        }
	}
}

// Add User function
void AddUser() {
	int choice;
	bool flag = true;
	
	while (flag) {
		cout << "------------" << "Add User" << "------------" << endl;
		cout << "Choose an option from below:" << endl;
		cout << "1. Add Admin\n2. Add Organizer\n3. Add Attendee\n4. Go Back\n0. Exit Program\n";
		cout << "Enter your choice: ";
		cin >> choice;
		
		if (choice == 1) {
            system("cls");
            RegisterAsAdmin();
            flag = false;
        }
        else if (choice == 2) {
            system("cls");
			RegisterAsOrganizer();
			flag = false;
        }
        else if (choice == 3) {
            system("cls");
            RegisterAsAttendee();
            flag = false;
        }
        else if (choice == 4) {
            system("cls");
            ManageUsersMenu();
            flag = false;
        }
        else if (choice == 0) {
            cout << "Logging you out and exiting program..." << endl;
	        flag = false;
        }
        else {
            cout << "Invalid choice! Try again.\n";
            system("pause");
        }
	}
}

// Delete User function
void DeleteUser() {
    int choice;
    bool flag = true;
    string username;
    string filename;

    while (flag) {
        cout << "------------ Delete User ------------" << endl;
        cout << "1. Delete Admin\n2. Delete Organizer\n3. Delete Attendee\n4. Go Back\n0. Exit Program\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) filename = "admins.txt";
        else if (choice == 2) filename = "organizers.txt";
        else if (choice == 3) filename = "attendees.txt";
        else if (choice == 4) { system("cls"); ManageUsersMenu(); return; }
        else if (choice == 0) { cout << "Exiting program...\n"; exit(0); }
        else { cout << "Invalid choice!\n"; continue; }

        cout << "Enter username to delete: ";
        cin >> username;

        ifstream fin(filename.c_str());
        ofstream temp("temp.txt");
        string line;
        bool found = false;

        while (getline(fin, line)) {
            string fileUser = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') {
                fileUser += line[i];
                i++;
            }
            if (fileUser != username) temp << line << endl;
            else found = true;
        }

        fin.close();
        temp.close();

        remove(filename.c_str());
        rename("temp.txt", filename.c_str());

        if (found)
            cout << "User " << username << " deleted successfully.\n";
        else
            cout << "User " << username << " not found.\n";

        flag = false;
    }
}

// Edit User function
void EditUser() {
    int choice;
    bool flag = true;
    string username;
    string newPass;
    string filename;

    while (flag) {
        cout << "------------ Edit User ------------" << endl;
        cout << "1. Edit Admin\n2. Edit Organizer\n3. Edit Attendee\n4. Go Back\n0. Exit Program\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) filename = "admins.txt";
        else if (choice == 2) filename = "organizers.txt";
        else if (choice == 3) filename = "attendees.txt";
        else if (choice == 4) { system("cls"); ManageUsersMenu(); return; }
        else if (choice == 0) { cout << "Exiting program...\n"; exit(0); }
        else { cout << "Invalid choice!\n"; continue; }

        cout << "Enter username to edit: ";
        cin >> username;

        ifstream fin(filename.c_str());
        ofstream temp("temp.txt");
        string line;
        bool found = false;

        while (getline(fin, line)) {
            string fileUser = "";
            int i = 0;
            while (i < line.length() && line[i] != ' ') {
                fileUser += line[i];
                i++;
            }

            if (fileUser == username) {
                cout << "Enter new password: ";
                cin >> newPass;

                string encryptedPass;
                if (choice == 1) {
                    Admin* tempUser = new Admin(); 
                    encryptedPass = tempUser->Encrypt(newPass);
                    delete tempUser;
                } else if (choice == 2) {
                    Organizer* tempUser = new Organizer(); 
                    encryptedPass = tempUser->Encrypt(newPass);
                    delete tempUser;
                } else if (choice == 3) {
                    Attendee* tempUser = new Attendee(); 
                    encryptedPass = tempUser->Encrypt(newPass);
                    delete tempUser;
                }

                temp << fileUser << " " << encryptedPass << endl;
                found = true;
            } else {
                temp << line << endl;
            }
        }

        fin.close();
        temp.close();

        remove(filename.c_str());
        rename("temp.txt", filename.c_str());

        if (found)
            cout << "User " << username << " updated successfully.\n";
        else
            cout << "User " << username << " not found.\n";

        flag = false;
    }
}

// Manage Events Menu
void ManageEventsMenu() {
    int choice;
    bool flag = true;

    while (flag) {
        cout << "------------ Manage Events ------------" << endl;
        cout << "Choose an option from below:" << endl;
        cout << "1. Add Event\n2. Edit Event\n3. Delete Event\n4. Go Back\n0. Exit Program\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            system("cls");
            AddEvent();
            flag = false;
        }
        else if (choice == 2) {
            system("cls");
            EditEvent();
            flag = false;
        }
        else if (choice == 3) {
            system("cls");
            DeleteEvent();
            flag = false;
        }
        else if (choice == 4) {
            system("cls");
            AdminPanel();
            flag = false;
        }
        else if (choice == 0) {
            cout << "Logging you out and exiting program..." << endl;
            flag = false;
        }
        else {
            cout << "Invalid choice! Try again.\n";
            system("pause");
        }
    }
}

// Add Event function
void AddEvent() {
    string name, date, venue;
    cout << "------------ Add Event ------------" << endl;
    cout << "Enter Event Name: ";
    cin >> name;
    cout << "Enter Event Date: ";
    cin >> date;
    cout << "Enter Event Venue: ";
    cin >> venue;

    Event* ev = new Event(name, date, venue);
    ev->SaveToFile();
    delete ev;

    cout << "Event added successfully!\n";
    system("pause");
    system("cls");
    ManageEventsMenu();
}

// Edit Event function
void EditEvent() {
    string oldName, newName, newDate, newVenue;
    cout << "------------ Edit Event ------------" << endl;
    cout << "Enter Event Name to edit: ";
    cin >> oldName;

    ifstream fin("events.txt");
    ofstream temp("temp.txt");
    string lineName, lineDate, lineVenue;
    bool found = false;

    while (fin >> lineName >> lineDate >> lineVenue) {
        if (lineName == oldName) {
            cout << "Enter new Event Name: ";
            cin >> newName;
            cout << "Enter new Event Date: ";
            cin >> newDate;
            cout << "Enter new Event Venue: ";
            cin >> newVenue;

            temp << newName << " " << newDate << " " << newVenue << endl;
            found = true;
        } else {
            temp << lineName << " " << lineDate << " " << lineVenue << endl;
        }
    }

    fin.close();
    temp.close();

    remove("events.txt");
    rename("temp.txt", "events.txt");

    if (found)
        cout << "Event updated successfully!\n";
    else
        cout << "Event not found!\n";

    system("pause");
    system("cls");
    ManageEventsMenu();
}

// Delete Event function
void DeleteEvent() {
    string delName;
    cout << "------------ Delete Event ------------" << endl;
    cout << "Enter Event Name to delete: ";
    cin >> delName;

    ifstream fin("events.txt");
    ofstream temp("temp.txt");
    string lineName, lineDate, lineVenue;
    bool found = false;

    while (fin >> lineName >> lineDate >> lineVenue) {
        if (lineName != delName) {
            temp << lineName << " " << lineDate << " " << lineVenue << endl;
        } else {
            found = true;
        }
    }

    fin.close();
    temp.close();

    remove("events.txt");
    rename("temp.txt", "events.txt");

    if (found)
        cout << "Event deleted successfully!\n";
    else
        cout << "Event not found!\n";

    system("pause");
    system("cls");
    ManageEventsMenu();
}

// Reports Menu
void ReportsMenu() {
    int choice;
    bool flag = true;

    while (flag) {
        cout << "------------ Reports Menu ------------" << endl;
        cout << "Choose an option from below:" << endl;
        cout << "1. User Reports\n2. Event Reports\n3. Go Back\n0. Exit Program\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            system("cls");
            UserReports();
            flag = false;
        }
        else if (choice == 2) {
            system("cls");
            EventReports();
            flag = false;
        }
        else if (choice == 3) {
            system("cls");
            AdminPanel();
            flag = false;
        }
        else if (choice == 0) {
            cout << "Logging you out and exiting program..." << endl;
            flag = false;
        }
        else {
            cout << "Invalid choice! Try again.\n";
            system("pause");
        }
    }
}

// User Reports function
void UserReports() {
    cout << "------------ User Reports (Total Users: " << User::GetTotalUsers() << ") ------------" << endl;
    ifstream file("admins.txt");
    string u, p;
    cout << "Admins:\n";
    while (file >> u >> p) {
        cout << u << endl;
    }
    file.close();

    file.open("organizers.txt");
    cout << "\nOrganizers:\n";
    while (file >> u >> p) {
        cout << u << endl;
    }
    file.close();

    file.open("attendees.txt");
    cout << "\nAttendees:\n";
    while (file >> u >> p) {
        cout << u << endl;
    }
    file.close();

    system("pause");
    system("cls");
    ReportsMenu();
}

// Event Reports function
void EventReports() {
    cout << "------------ Event Reports ------------" << endl;
    ifstream file("events.txt");
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();

    system("pause");
    system("cls");
    ReportsMenu();
}

// View Events in Organizer Panel
void ViewEventsOrganizerPanel() {
    cout << "------------ Event Reports ------------" << endl;
    ifstream file("events.txt");
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();

    system("pause");
    system("cls");
    OrganizerPanel();
}

// View Events in Attendee Panel
void ViewEventsAttendeePanel() {
    cout << "------------ Event Reports ------------" << endl;
    ifstream file("events.txt");
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();

    system("pause");
    system("cls");
    AttendeePanel();
}

// Organizer Menu function
void OrganizerLoginMenu() {
	int choice;
	bool flag = true;

    while (flag == true) {
        cout << "\nChoose an option from below: " << endl;
        cout << "1. Login as Organizer" << endl;
        cout << "2. Register as Organizer" << endl;
        cout << "3. Go Back" << endl;
        cout << "0. Exit Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program." << endl;
            break;
        } 
        else if (choice == 1) {
            cout << "Redirecting to Organizer Login Panel.." << endl;
            flag = false;
            system("cls");
            LoginAsOrganizer();
        } 
        else if (choice == 2) {
            cout << "Redirecting to Organizer Registration Panel..." << endl;
            flag = false;
            system("cls");
            RegisterAsOrganizer();
        } 
        else if (choice == 3) {
            cout << "Redirecting to Main Menu..." << endl;
            flag = false;
            system("cls");
            MainMenu();
        } 
        else {
            cout << "Invalid choice! Please enter 0, 1, 2, or 3.\n";
        }
    }
}

// Login and validation for Organizer
void LoginAsOrganizer() {
    Organizer* organizer = new Organizer();

    if (organizer->LoginUser()) {
        system("cls");
        OrganizerPanel();
    } 
    else {
        cout << "Login failed! Returning to Login Menu...\n";
        system("pause");
        system("cls");
        OrganizerLoginMenu();
    }
    
    delete organizer;
}

// Registration for Organizer
void RegisterAsOrganizer() {
    Organizer* organizer = new Organizer();
    organizer->RegisterUser();
    system("cls");

    while (true) {
        if (organizer->LoginUser()) {
            system("cls");
            OrganizerPanel();
            break;
        } 
        else {
            cout << "Login failed! Try again.\n";
        }
    }
    
    delete organizer;
}

// Organizer Panel display function
void OrganizerPanel() {
	int choice;
	bool flag = true;
	
	while (flag) {
	    PanelWelcome("Organizer");
	    cout << "Choose an option from below:" << endl;
	    cout << "1. Create Event\n2. View Events\n3. Logout\n0. Exit Program" << endl;
	    cout << "Enter your choice: ";	    
	    cin >> choice;
	
	    if (choice == 0) {
	        cout << "Logging you out and exiting program..." << endl;
	        flag = false;
	    }
	    else if (choice == 1) {
	        system("cls");
	        AddEvent();
	        flag = false;
	    }
	    else if (choice == 2) {
	        system("cls");
	        ViewEventsOrganizerPanel();
	        flag = false;
	    }
	    else if (choice == 3) {
	        system("cls");
	        OrganizerLoginMenu();
	        flag = false;
	    }
	    else {
	        cout << "Invalid choice! Try again.\n";
	        system("pause");
	        system("cls");
	    }
	}
}

// Attendee Menu function
void AttendeeLoginMenu() {
	int choice;
	bool flag = true;

    while (flag == true) {
        cout << "\nChoose an option from below: " << endl;
        cout << "1. Login as Attendee" << endl;
        cout << "2. Register as Attendee" << endl;
        cout << "3. Go Back" << endl;
        cout << "0. Exit Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program." << endl;
            break;
        } 
        else if (choice == 1) {
            cout << "Redirecting to Attendee Login Panel.." << endl;
            flag = false;
            system("cls");
            LoginAsAttendee();
        } 
        else if (choice == 2) {
            cout << "Redirecting to Attendee Registration Panel..." << endl;
            flag = false;
            system("cls");
            RegisterAsAttendee();
        } 
        else if (choice == 3) {
            cout << "Redirecting to Main Menu..." << endl;
            flag = false;
            system("cls");
            MainMenu();
        } 
        else {
            cout << "Invalid choice! Please enter 0, 1, 2, or 3.\n";
        }
    }
}

// Login and validation for Attendee
void LoginAsAttendee() {
    Attendee* attendee = new Attendee();

    if (attendee->LoginUser()) {
        system("cls");
        AttendeePanel();
    } 
    else {
        cout << "Login failed! Returning to Login Menu...\n";
        system("pause");
        system("cls");
        AttendeeLoginMenu();
    }
    
    delete attendee;
}

// Registration for Attendee
void RegisterAsAttendee() {
    Attendee* attendee = new Attendee();
    attendee->RegisterUser();
    system("cls");

    while (true) {
        if (attendee->LoginUser()) {
            system("cls");
            AttendeePanel();
            break;
        } 
        else {
            cout << "Login failed! Try again.\n";
        }
    }
    
    delete attendee;
}

// Attendee Panel display function
void AttendeePanel() {
	int choice;
	bool flag = true;
	
	while (flag) {
	    PanelWelcome("Attendee");
	    cout << "Choose an option from below:" << endl;
	    cout << "1. View Events\n2. Logout\n0. Exit Program" << endl;
	    cout << "Enter your choice: ";	    
	    cin >> choice;
	
	    if (choice == 0) {
	        cout << "Logging you out and exiting program..." << endl;
	        flag = false;
	    }
	    else if (choice == 1) {
	        system("cls");
	        ViewEventsAttendeePanel();
	        flag = false;
	    }
	    else if (choice == 2) {
	        system("cls");
	        AttendeeLoginMenu();
	        flag = false;
	    }
	    else {
	        cout << "Invalid choice! Try again.\n";
	        system("pause");
	        system("cls");
	    }
	}
}

// ---------------END OF: FUNCTION DEFINITIONS--------------- //

// Program Entry Point. Starts execution from here. (The BIG BOSS of the code)
int main() {
	MainMenu();
	
	return 0;
}
