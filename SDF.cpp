#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <exception>
#include <stdexcept>
#include <fstream>   
#include <sstream>   

using namespace std;
 
class Donor;
class Admin;
class Hospital;
class Patient;
 
class Blood
{
private:
    string bloodType;
    float quantity;
 
public:
    Blood()
    {
        cout << "Enter Blood Information:" << endl;
        cout << "Enter Blood Type: ";
        cin >> bloodType;
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    
    Blood(string type, float qty)
    {
        bloodType = type;
        quantity = qty;
    }


    string getFileString()
    {
        return bloodType + "," + to_string(quantity);
    }
 
    float getQuantity()
    {
        return quantity;
    }
 
    string getBloodType()
    {
        return bloodType;
    }
 
    void setQuantityZero()
    {
        quantity = 0;
    }
 
    void addQuantity(float amount)
    {
        quantity += amount;
        cout << "Blood Quantity " << amount << " Of Type " << bloodType << " Added" << endl;
    }
 
    void removeQuantity(float amount)
    {
        quantity -= amount;
        cout << "Blood Quantity " << amount << " Of Type " << bloodType << " Used" << endl;
    }
 
    void displayBlood()
    {
        cout << "BloodType: " << bloodType << endl;
        cout << "Quantity: " << quantity << endl;
    }
};
 
class User
{
protected:
    string userID;
    string password;
 
public:
    User()
    {
        string tempPass;
 
        cout << "Set Details:" << endl;
        cout << "Set ID: ";
        cin >> userID;
 
        do
        {
            cout << "Set password: ";
            cin >> tempPass;
 
            int lowerCaseAlphabets = 0;
            int upperCaseAlphabets = 0;
            int numCount = 0;
            int specialCount = 0;
 
            for (int i = 0; i < tempPass.length(); i++)
            {
                char ch = tempPass[i];
 
                if (ch >= 'a' && ch <= 'z')
                    lowerCaseAlphabets++;
                else if (ch >= 'A' && ch <= 'Z')
                    upperCaseAlphabets++;
                else if (ch >= '0' && ch <= '9')
                    numCount++;
                else
                {
                    specialCount++;
                }
            }
 
            if (tempPass.length() < 8)
            {
                cout << "Password must be atleast 8 characters" << endl;
                cout << "Enter again:" << endl;
                continue;
            }
 
            if (lowerCaseAlphabets == 0 || upperCaseAlphabets == 0 || numCount == 0 || specialCount == 0)
            {
                cout << "Password must contain a mixture of lowerCase alphabets, upperCase alphabets, numbers and special characters" << endl;
                cout << "Enter again:" << endl;
                continue;
            }
 
            cout << "Password Set Successfully" << endl;
            password = tempPass;
            break;
        } while (true);
    }

    
    User(string id, string pass)
    {
        userID = id;
        password = pass;
    }


    virtual string getFileString()
    {
        return userID + "," + password;
    }
 
    virtual ~User(){}
 
    User(int x){}
 
    string getUserID()
    {
        return userID;
    }
 
    void login(string id)
    {
        string pass;
        cout << "Enter password: ";
        cin >> pass;
 
        if (pass != password)
        {
            throw runtime_error("Incorrect Password");
        }
 
        cout << "Login Successful" << endl;
    }
 
    void logout()
    {
        cout << "Logged Out" << endl;
    }
 
    virtual void displayDetails() = 0;
};
 
class Donor : public User
{
private:
    int age;
    float weight;
    Blood *bloodPtr;
    Admin *adminPtr;
 
    void checkEligibilty()
    {
        if (age < 18 || weight < 50)
        {
            throw out_of_range("Age must be greater than or equal to 18 and weight must be greater than or equal to 50kg");
        }
        else
        {
            cout << "You are eligible to Donate " << endl;
        }
    }
 
public:
    Donor()
    {
        cout << "Enter Donor Information " << endl;
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter weight: ";
        cin >> weight;
        checkEligibilty();
        bloodPtr = new Blood;
    }


    Donor(string id, string pass, int a, float w, string bType, float bQty) : User(id, pass)
    {
        age = a;
        weight = w;
        bloodPtr = new Blood(bType, bQty);
        adminPtr = nullptr;
    }

    string getFileString() override
    {
        return User::getFileString() + "," + to_string(age) + "," + to_string(weight) + "," + bloodPtr->getFileString();
    }
 
    void updateDonatableQuantity()
    {
        float amount;
        cout << "Enter donatable blood quantity to be added: ";
        cin >> amount;
        bloodPtr->addQuantity(amount);
    }
 
    void donate();
 
    void addAdmin(Admin *aptr)
    {
        adminPtr = aptr;
    }
 
    Blood *getBlood()
    {
        return bloodPtr;
    }
 
    ~Donor()
    {
        delete bloodPtr;
    }
 
    void displayDetails() override
    {
        cout << "Displaying Donor Details:" << endl;
        cout << "Age: " << age << endl;
        cout << "Weight: " << weight << endl;
        cout << "Donor's Blood Details:" << endl;
        bloodPtr->displayBlood();
    }
};
 
class Patient
{
    string patientID;
    string name;
    int age;
    Blood *bloodPtr;
    int urgencyLevel;
 
public:
    Patient()
    {
        cout << "Enter Patient Information " << endl;
        cout << "Enter PatientID: ";
        cin >> patientID;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter urgency level: ";
        cin >> urgencyLevel;
        cout << "Enter Patient's Blood Requirements:" << endl;
        bloodPtr = new Blood;
    }
 
    ~Patient()
    {
        delete bloodPtr;
    }
 
    int getUrgencyLevel()
    {
        return urgencyLevel;
    }
 
    Blood *getBloodPointer()
    {
        return bloodPtr;
    }
 
    void displayPatientDetails()
    {
        cout << "Displaying Patient Information:" << endl;
        cout << "PatientID: " << patientID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Urgency Level: " << urgencyLevel << endl;
        cout << "Patient's Blood Requirements:" << endl;
        bloodPtr->displayBlood();
    }
};
 
struct PatientCompare
{
    bool operator()(Patient *p1, Patient *p2)
    {
        return (p1->getUrgencyLevel() < p2->getUrgencyLevel());
    }
};
 
class Hospital : public User
{
private:
    Admin *adminPtr;
    string name, address;
    priority_queue<Patient *, vector<Patient *>, PatientCompare> patientsPtr;
 
public:
    Hospital()
    {
        cout << "Enter Hospital Information:" << endl;
        cin.ignore();
        cout << "Enter name: ";
        getline(cin, name);
        cout << "Enter Address: ";
        getline(cin, address);
    }


    Hospital(string id, string pass, string hName, string hAddress) : User(id, pass)
    {
        name = hName;
        address = hAddress;
        adminPtr = nullptr;
    }


    string getFileString() override
    {
        return User::getFileString() + "," + name + "," + address;
    }
 
    void setAdminPtr(Admin *aptr)
    {
        adminPtr = aptr;
    }
 
    void addPatient()
    {
        Patient *newPatient = new Patient();
        patientsPtr.push(newPatient);
    }
 
    void displayDetails() override
    {
        cout << "Displaying Hospital Details: " << endl;
        cout << "Name: " << name << endl;
        cout << "Address: " << address << endl;
        cout << "Number of Patients: " << patientsPtr.size() << endl;
 
        cout << "Displaying Details of patients admitted in the hospital" << endl;
        auto pq = patientsPtr;
        int cnt = 1;
        while(pq.size() > 0)
        {
            cout << "For Patient " << cnt << ":" << endl;
            (pq.top())->displayPatientDetails();
            pq.pop();
            cnt++;
        }
    }
 
    void requestBlood();
 
    priority_queue<Patient *, vector<Patient *>, PatientCompare> getPatientQueueForMemoryCleanUp()
    {
        return patientsPtr;
    }
};
 
class Admin : public User
{
private:
    vector<Blood *> bloodInventory;
    vector<Hospital *> hospitals;
    vector<Donor *> donors;
 
public:
    Admin() : User(1)
    {
        userID = "Admin@1234";
        password = "BloodBank@2026";
    }
 
    ~Admin()
    {
        for(int i = 0; i < bloodInventory.size(); i++)
        {
            delete bloodInventory[i];
        }
    }

    
    vector<Blood*> getInventory()
    {
        return bloodInventory;
    }

 
    void loadInventoryBlood(string type, float qty)
    {
        bloodInventory.push_back(new Blood(type, qty));
    }


    void loadHospitalData(Hospital* h)
    {
        hospitals.push_back(h);
    }


    void loadDonorData(Donor* d)
    {
        donors.push_back(d);
    }
 
    void registerHospital(Hospital *newHospital)
    {
        newHospital->setAdminPtr(this);
        hospitals.push_back(newHospital);
        cout << "Hospital registered successfully" << endl;
    }
 
    void registerDonor(Donor *newDonor)
    {
        newDonor->addAdmin(this);
        donors.push_back(newDonor);
        cout << "Donor registered successfully" << endl;
    }
 
    void addBlood(Donor *d)
    {
        Blood *donorBlood = d->getBlood();
        string bloodType = donorBlood->getBloodType();
        bool isPresent = false;
        int inventoryIndex = -1;
 
        for (int i = 0; i < bloodInventory.size(); i++)
        {
            if (bloodType == bloodInventory[i]->getBloodType())
            {
                isPresent = true;
                inventoryIndex = i;
                break;
            }
        }
 
        if (isPresent == true)
        {
            bloodInventory[inventoryIndex]->addQuantity(donorBlood->getQuantity());
            donorBlood->setQuantityZero();
        }
 
        else
        {
            Blood *newBloodToAdd = new Blood(*donorBlood);
            newBloodToAdd->setQuantityZero();
            newBloodToAdd->addQuantity(donorBlood->getQuantity());
            donorBlood->removeQuantity(donorBlood->getQuantity());
 
            bloodInventory.push_back(newBloodToAdd);
        }
    }
 
    void supplyBlood(Patient *patient)
    {
        bool isPresent = false;
        Blood *patientBlood = patient->getBloodPointer();
        int inventoryIndex = -1;
 
        for (int i = 0; i < bloodInventory.size(); i++)
        {
            if (bloodInventory[i]->getBloodType() == patientBlood->getBloodType())
            {
                isPresent = true;
                inventoryIndex = i;
                break;
            }
        }
 
        if (isPresent == false)
        {
            cout << "BloodType Not Present" << endl;
            return;
        }
 
        if (bloodInventory[inventoryIndex]->getQuantity() < patientBlood->getQuantity())
        {
            cout << "Blood Request Approved" << endl;
            cout << "Insufficient Blood Available, Inducting the amount present" << endl;
            patientBlood->removeQuantity(bloodInventory[inventoryIndex]->getQuantity());
            bloodInventory[inventoryIndex]->setQuantityZero();
 
            cout << "Inducted the amount that was present" << endl << endl;
            return;
        }
 
        cout << "Blood Request Approved" << endl;
        cout << "Sufficient Blood Available, Inducting the blood" << endl;
        bloodInventory[inventoryIndex]->removeQuantity(patientBlood->getQuantity());
        patientBlood->setQuantityZero();
        cout << "Blood Inducted Successfully" << endl << endl;
    }
 
    void displayDetails()
    {
        cout << "No. of blood types in inventory: " << bloodInventory.size() << endl;
        for(auto b : bloodInventory)
        {
            cout << " - Type: " << b->getBloodType() << " | Quantity: " << b->getQuantity() << endl;
        }
        cout << "No. of hospitals registered: " << hospitals.size() << endl;
        cout << "No. of donors registered: " << donors.size() << endl;
    }
};
 
void Donor :: donate()
{
    adminPtr->addBlood(this);
    cout << "Blood Donated " << endl;
    cout << "Thanks for the kind gesture" << endl;
    cout << "Refreshments received by Donor" << endl;
}
 
void Hospital :: requestBlood()
{
    if(patientsPtr.empty())
    {
        cout << "No patients admitted currently" << endl;
        return;
    }
    adminPtr->supplyBlood(patientsPtr.top());
    Patient* ptr = patientsPtr.top();
    patientsPtr.pop();
    delete ptr;
}
 
template<class T>
int loginUser(vector<T*> v)
{
    string id;
    cout << "Enter User Id: ";
    cin >> id;
 
    for(int i = 0; i < v.size(); i++)
    {
        if(v[i]->getUserID() == id)
        {
            v[i]->login(id);
            return i;
        }
    }
 
    throw runtime_error("Incorrect UserID");
}


void saveAllData(const vector<Donor*>& donors, const vector<Hospital*>& hospitals, Admin* admin) 
{
    ofstream donorFile("donors.txt");
    for (auto d : donors) donorFile << d->getFileString() << endl;
    donorFile.close();

    ofstream hospFile("hospitals.txt");
    for (auto h : hospitals) hospFile << h->getFileString() << endl;
    hospFile.close();

    ofstream invFile("inventory.txt");
    vector<Blood*> inv = admin->getInventory();
    for (auto b : inv) invFile << b->getFileString() << endl;
    invFile.close();
}


void loadAllData(vector<Donor*>& donors, vector<Hospital*>& hospitals, Admin* admin) 
{
    string line;
    
    ifstream donorFile("donors.txt");
    if(donorFile.is_open()) {
        while (getline(donorFile, line)) {
            stringstream ss(line);
            string id, pass, ageStr, wStr, bType, bQty;
            getline(ss, id, ','); getline(ss, pass, ','); getline(ss, ageStr, ','); 
            getline(ss, wStr, ','); getline(ss, bType, ','); getline(ss, bQty, ',');
            if(!id.empty()) {
                Donor* d = new Donor(id, pass, stoi(ageStr), stof(wStr), bType, stof(bQty));
                d->addAdmin(admin);
                admin->loadDonorData(d);
                donors.push_back(d);
            }
        }
        donorFile.close();
    }

    ifstream hospFile("hospitals.txt");
    if(hospFile.is_open()) {
        while (getline(hospFile, line)) {
            stringstream ss(line);
            string id, pass, name, address;
            getline(ss, id, ','); getline(ss, pass, ','); 
            getline(ss, name, ','); getline(ss, address, ',');
            if(!id.empty()) {
                Hospital* h = new Hospital(id, pass, name, address);
                h->setAdminPtr(admin);
                admin->loadHospitalData(h);
                hospitals.push_back(h);
            }
        }
        hospFile.close();
    }

    ifstream invFile("inventory.txt");
    if(invFile.is_open()) {
        while (getline(invFile, line)) {
            stringstream ss(line);
            string type, qty;
            getline(ss, type, ','); getline(ss, qty, ',');
            if(!type.empty()) {
                admin->loadInventoryBlood(type, stof(qty));
            }
        }
        invFile.close();
    }
}
 
int main()
{
    bool isException = false;
    int index = -1;
    int numberOfTimes = 0;
 
    vector<Admin*> admins;
    vector<Hospital*> hospitals;
    vector<Donor*> donors;
 
    Admin* newAdmin = new Admin;
    admins.push_back(newAdmin);

  
    loadAllData(donors, hospitals, newAdmin);
 
    do
    {
        int choice1 = -1, choice2 = -1;
        lb:
        cout << "Enter the choice to login:" << endl;
        cout << "1-Admin" << endl;
        cout << "2-Donor" << endl;
        cout << "3-Hospital" << endl;
        cout << "4- Exit" << endl;
        cin >> choice1;
        switch (choice1)
        {
 
        case 1:
            numberOfTimes = 0;
            do
            {
                isException = false;
                try
                {
                    index = loginUser(admins);
                }
                catch(runtime_error &re)
                {
                    cout << re.what() << endl;
                    cout << "Enter Credentials Again:" << endl;
                    numberOfTimes++;
                    isException = true;
                }
                if(numberOfTimes >= 3)
                {
                    cout << "Enter incorrect info 3 times, taking back to main control panel" << endl;
                    goto lb;
                }
            } while(isException);
            do
            {
                lb2:
 
                cout << "Enter the choice:" << endl;
                cout << "1- Register Hospital" << endl;
                cout << "2- Register Donor" << endl;
                cout << "3- Display Details" << endl;
                cout << "4- Logout" << endl;
                cin >> choice2;
 
                switch (choice2)
                {
                case 1:
                {
                    Hospital* hPtr = new Hospital;
                    admins[index]->registerHospital(hPtr);
                    hospitals.push_back(hPtr);
                    break;
                }
                case 2:
                {
                    try
                    {
                        Donor* dPtr = new Donor;
                        admins[index]->registerDonor(dPtr);
                        donors.push_back(dPtr);
                        break;
                    }
                    catch(out_of_range& ofr)
                    {
                        cout << ofr.what() << endl;
                        cout << "Couldn't Register Donor" << endl;
                        goto lb2;
                    }
                }
 
                case 3:
                    admins[index]->displayDetails();
                    break;
 
                case 4:
                    admins[index]->logout();
                    break;
 
                default:
                    cout << "Invalid choice, enter again!" << endl;
                }
                if(choice2 == 4) break;
            } while(true);
            break;
 
        case 2:
            numberOfTimes = 0;
            do
            {
                isException = false;
                try
                {
                    index = loginUser(donors);
                }
                catch(runtime_error &re)
                {
                    cout << re.what() << endl;
                    cout << "Enter Credentials Again:" << endl;
                    numberOfTimes++;
                    isException = true;
                }
                if(numberOfTimes >= 3)
                {
                    cout << "Enter incorrect info 3 times, taking back to main control panel" << endl;
                    goto lb;
                }
            } while(isException);
            do
            {
                cout << "Enter the choice:" << endl;
                cout << "1- Add Donatable Quantity" << endl;
                cout << "2- Donate Blood" << endl;
                cout << "3- Display Information" << endl;
                cout << "4- Logout" << endl;
                cin >> choice2;
 
                switch (choice2)
                {
                case 1:
                    donors[index]->updateDonatableQuantity();
                    break;
 
                case 2:
                    donors[index]->donate();
                    break;
 
                case 3:
                    donors[index]->displayDetails();
                    break;
 
                case 4:
                    donors[index]->logout();
                    break;
 
                default:
                    cout << "Invalid choice, enter again!" << endl;
                }
                if(choice2 == 4) break;
            } while(true);
            break;
 
        case 3:
            numberOfTimes = 0;
            do
            {
                isException = false;
                try
                {
                    index = loginUser(hospitals);
                }
                catch(runtime_error &re)
                {
                    cout << re.what() << endl;
                    cout << "Enter Credentials Again:" << endl;
                    numberOfTimes++;
                    isException = true;
                }
                if(numberOfTimes >= 3)
                {
                    cout << "Enter incorrect info 3 times, taking back to main control panel" << endl;
                    goto lb;
                }
            } while(isException);
            do
            {
                cout << "Enter the choice:" << endl;
                cout << "1- Add Patients" << endl;
                cout << "2- Request Blood" << endl;
                cout << "3- Display Information" << endl;
                cout << "4- Logout" << endl;
                cin >> choice2;
 
                switch (choice2)
                {
                case 1:
                    do
                    {
                        int choice3 = -1;
                        hospitals[index]->addPatient();
                        cout << "Enter 1 to add another patient and add 2 to return to panel: " << endl;
                        cin >> choice3;
 
                        if(choice3 == 1) continue;
                        else if(choice3 == 2) break;
                        else
                        {
                            cout << "Invalid choice, enter again!" << endl;
                        }
                    } while (true);
                    break;
 
                case 2:
                    hospitals[index]->requestBlood();
                    break;
 
                case 3:
                    hospitals[index]->displayDetails();
                    break;
 
                case 4:
                    hospitals[index]->logout();
                    break;
 
                default:
                    cout << "Invalid choice, enter again!" << endl;
                }
                if(choice2 == 4) break;
            } while(true);
            break;
 
        case 4:
            break;
 
        default:
            cout << "Invalid choice, enter again!" << endl;
        }
 
    if(choice1 == 4) break;
    } while (true);
 
  
    saveAllData(donors, hospitals, newAdmin);
 
    for(int i = 0; i < hospitals.size(); i++)
    {
        priority_queue<Patient *, vector<Patient *>, PatientCompare> patients= hospitals[i]->getPatientQueueForMemoryCleanUp();
        while(patients.size() > 0)
        {
            delete patients.top();
            patients.pop();
        }
 
        delete hospitals[i];
    }
 
    for(int i = 0; i < donors.size(); i++)
    {
        delete donors[i];
    }
 
    for(int i = 0; i < admins.size(); i++)
    {
        delete admins[i];
    }
 
    return 0;
}
