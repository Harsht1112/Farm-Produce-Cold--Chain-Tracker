
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstring>

using namespace std;

const int MAX_BATCHES = 100;

// Structure for binary file
struct ProduceRecord
{
    int batchID;
    char produceName[50];
    float quantity;
    float temperature;
    char storageLocation[50];
};

// ================= BASE CLASS =================

class Produce
{
protected:
    int batchID;
    string produceName;
    float quantity;
    float temperature;
    string storageLocation;

public:
    static int totalBatches;

    // Default constructor
    Produce()
    {
        batchID = 0;
        produceName = "";
        quantity = 0;
        temperature = 0;
        storageLocation = "";
    }

    // Parameterized constructor
    Produce(int id, string name, float q,
            float temp, string location)
    {
        batchID = id;
        produceName = name;
        quantity = q;
        temperature = temp;
        storageLocation = location;
    }

    // Copy constructor
    Produce(const Produce& p)
    {
        batchID = p.batchID;
        produceName = p.produceName;
        quantity = p.quantity;
        temperature = p.temperature;
        storageLocation = p.storageLocation;
    }

    // Virtual destructor
    virtual ~Produce()
    {
    }

    // Input function
    virtual void input()
    {
        cout << "Enter Batch ID: ";
        cin >> batchID;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Produce Name: ";
        getline(cin, produceName);

        cout << "Enter Quantity (kg): ";
        cin >> quantity;

        cout << "Enter Temperature (C): ";
        cin >> temperature;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Storage Location: ";
        getline(cin, storageLocation);
    }

    // Display function
    virtual void displayProduce() const
    {
        cout << "\n---------- Produce Details ----------";
        cout << "\nBatch ID: " << batchID;
        cout << "\nProduce Name: " << produceName;
        cout << "\nQuantity: " << quantity << " kg";
        cout << "\nTemperature: " << temperature << " C";
        cout << "\nStorage Location: " << storageLocation;
        cout << "\n------------------------------------\n";
    }

    // Inline function
    inline float getQuantity() const
    {
        return quantity;
    }

    int getBatchID() const
    {
        return batchID;
    }

    string getName() const
    {
        return produceName;
    }

    float getTemperature() const
    {
        return temperature;
    }

    // Static function
    static void showTotalBatches()
    {
        cout << "\nTotal active batches: "
             << totalBatches << endl;
    }

    // Friend function
    friend void showTemperature(const Produce& p);

    // Type conversion: Produce to float
    operator float() const
    {
        return quantity;
    }

    // Operator ==
    bool operator==(const Produce& p) const
    {
        return batchID == p.batchID;
    }

    // Operator <
    bool operator<(const Produce& p) const
    {
        return quantity < p.quantity;
    }

    // Operator !=
    bool operator!=(const Produce& p) const
    {
        return batchID != p.batchID;
    }

    // Input/output operator
    friend ostream& operator<<(ostream& out,
                               const Produce& p);

    friend istream& operator>>(istream& in,
                               Produce& p);

    // Binary file conversion
    ProduceRecord toRecord() const;

    void fromRecord(const ProduceRecord& r);
};

// Static member definition
int Produce::totalBatches = 0;

// Friend function
void showTemperature(const Produce& p)
{
    cout << "\nTemperature: "
         << p.temperature << " C\n";
}

// Output operator
ostream& operator<<(ostream& out, const Produce& p)
{
    out << "\nBatch ID: " << p.batchID;
    out << "\nName: " << p.produceName;
    out << "\nQuantity: " << p.quantity;
    out << "\nTemperature: " << p.temperature;
    out << "\nLocation: " << p.storageLocation;

    return out;
}

// Input operator
istream& operator>>(istream& in, Produce& p)
{
    p.input();
    return in;
}

// ================= DERIVED CLASS 1 =================

class FreshProduce : public Produce
{
private:
    string harvestDate;

public:
    FreshProduce()
    {
        harvestDate = "Not specified";
    }

    void input() override
    {
        Produce::input();

        cout << "Enter Harvest Date: ";
        getline(cin, harvestDate);
    }

    void displayProduce() const override
    {
        Produce::displayProduce();

        cout << "Category: Fresh Produce";
        cout << "\nHarvest Date: "
             << harvestDate << endl;
    }
};

// ================= DERIVED CLASS 2 =================

class FrozenProduce : public Produce
{
private:
    float freezingDuration;

public:
    FrozenProduce()
    {
        freezingDuration = 0;
    }

    void input() override
    {
        Produce::input();

        cout << "Enter Freezing Duration (hours): ";
        cin >> freezingDuration;
    }

    void displayProduce() const override
    {
        Produce::displayProduce();

        cout << "Category: Frozen Produce";
        cout << "\nFreezing Duration: "
             << freezingDuration << " hours\n";
    }
};

// ================= FILE HANDLING =================

// Convert object into binary record
ProduceRecord Produce::toRecord() const
{
    ProduceRecord r{};

    r.batchID = batchID;

    strncpy(r.produceName,
            produceName.c_str(), 49);
    r.produceName[49] = '\0';

    r.quantity = quantity;
    r.temperature = temperature;

    strncpy(r.storageLocation,
            storageLocation.c_str(), 49);
    r.storageLocation[49] = '\0';

    return r;
}

// Load record into object
void Produce::fromRecord(const ProduceRecord& r)
{
    batchID = r.batchID;
    produceName = r.produceName;
    quantity = r.quantity;
    temperature = r.temperature;
    storageLocation = r.storageLocation;
}

// Save data to both files
void saveFiles(Produce batches[], int n)
{
    // Binary file
    ofstream binaryFile("produce.dat",
                       ios::binary | ios::trunc);

    if (!binaryFile)
    {
        cout << "Error saving binary file!\n";
        return;
    }

    // Text file
    ofstream textFile("produce.txt",
                     ios::trunc);

    if (!textFile)
    {
        cout << "Error saving text file!\n";
        binaryFile.close();
        return;
    }

    for (int i = 0; i < n; i++)
    {
        ProduceRecord r = batches[i].toRecord();

        binaryFile.write(
            reinterpret_cast<char*>(&r),
            sizeof(r));

        textFile << "Batch ID: "
                 << r.batchID << endl;

        textFile << "Name: "
                 << r.produceName << endl;

        textFile << "Quantity: "
                 << r.quantity << " kg" << endl;

        textFile << "Temperature: "
                 << r.temperature << " C" << endl;

        textFile << "Location: "
                 << r.storageLocation << endl;

        textFile << "------------------------\n";
    }

    binaryFile.close();
    textFile.close();

    cout << "Files saved successfully!\n";
}

// Load records from binary file
int loadBinaryFile(Produce batches[])
{
    ifstream file("produce.dat", ios::binary);

    if (!file)
        return 0;

    ProduceRecord r;
    int count = 0;

    while (file.read(reinterpret_cast<char*>(&r),
                     sizeof(r)))
    {
        if (count < MAX_BATCHES)
        {
            batches[count].fromRecord(r);
            count++;
        }
    }

    file.close();

    return count;
}

// Read text file
void readTextFile()
{
    ifstream file("produce.txt");

    if (!file)
    {
        cout << "\nText file not found!\n";
        return;
    }

    string line;

    cout << "\n========== TEXT FILE ==========\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

// Read binary file
void readBinaryFile()
{
    ifstream file("produce.dat", ios::binary);

    if (!file)
    {
        cout << "\nBinary file not found!\n";
        return;
    }

    ProduceRecord r;

    cout << "\n========== BINARY FILE ==========\n";

    while (file.read(reinterpret_cast<char*>(&r),
                     sizeof(r)))
    {
        cout << "\nBatch ID: " << r.batchID;
        cout << "\nName: " << r.produceName;
        cout << "\nQuantity: " << r.quantity;
        cout << "\nTemperature: " << r.temperature;
        cout << "\nLocation: " << r.storageLocation;
        cout << "\n----------------------------\n";
    }

    file.close();
}

// ================= VALIDATION =================

bool validProduce(const Produce& p)
{
    if (p.getBatchID() <= 0)
        return false;

    if (p.getName().empty())
        return false;

    if (p.getQuantity() <= 0)
        return false;

    if (p.getTemperature() < -50 ||
        p.getTemperature() > 50)
        return false;

    return true;
}

// Check duplicate IDs
bool duplicateID(Produce batches[],
                 int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (batches[i].getBatchID() == id)
            return true;
    }

    return false;
}

// ================= CRUD OPERATIONS =================

// Add batch
void addBatch(Produce batches[], int& n)
{
    if (n >= MAX_BATCHES)
    {
        cout << "\nStorage is full!\n";
        return;
    }

    Produce temp;

    cout << "\n===== ADD BATCH =====\n";

    cin >> temp;

    if (!validProduce(temp))
    {
        cout << "\nInvalid data entered!\n";
        cout << "ID must be positive.\n";
        cout << "Name cannot be empty.\n";
        cout << "Quantity must be positive.\n";
        cout << "Temperature must be between -50 and 50.\n";
        return;
    }

    if (duplicateID(batches, n,
                    temp.getBatchID()))
    {
        cout << "\nBatch ID already exists!\n";
        return;
    }

    batches[n] = temp;
    n++;

    Produce::totalBatches = n;

    saveFiles(batches, n);

    cout << "\nBatch added successfully!\n";
}

// Display batches
void displayAll(Produce batches[], int n)
{
    if (n == 0)
    {
        cout << "\nNo batches available!\n";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        batches[i].displayProduce();
    }
}

// Search batch
void searchBatch(Produce batches[], int n)
{
    int id;

    cout << "\nEnter Batch ID to search: ";
    cin >> id;

    for (int i = 0; i < n; i++)
    {
        if (batches[i].getBatchID() == id)
        {
            cout << "\nRecord found!\n";
            batches[i].displayProduce();
            return;
        }
    }

    cout << "\nRecord not found!\n";
}

// Update batch
void updateBatch(Produce batches[], int n)
{
    int id;

    cout << "\nEnter Batch ID to update: ";
    cin >> id;

    for (int i = 0; i < n; i++)
    {
        if (batches[i].getBatchID() == id)
        {
            cout << "\nEnter updated details:\n";

            Produce temp;
            cin >> temp;

            if (!validProduce(temp))
            {
                cout << "\nInvalid data!\n";
                return;
            }

            // Keep the original ID
            if (temp.getBatchID() != id)
            {
                cout << "\nBatch ID cannot be changed!\n";
                return;
            }

            batches[i] = temp;

            saveFiles(batches, n);

            cout << "\nBatch updated successfully!\n";
            return;
        }
    }

    cout << "\nRecord not found!\n";
}

// Delete batch
void deleteBatch(Produce batches[], int& n)
{
    int id;

    cout << "\nEnter Batch ID to delete: ";
    cin >> id;

    for (int i = 0; i < n; i++)
    {
        if (batches[i].getBatchID() == id)
        {
            char confirm;

            cout << "Are you sure? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
            {
                for (int j = i; j < n - 1; j++)
                {
                    batches[j] = batches[j + 1];
                }

                n--;

                Produce::totalBatches = n;

                saveFiles(batches, n);

                cout << "\nBatch deleted successfully!\n";
            }
            else
            {
                cout << "\nDeletion cancelled.\n";
            }

            return;
        }
    }

    cout << "\nRecord not found!\n";
}

// ================= CA3 DEMONSTRATIONS =================

// Polymorphism
void polymorphismDemo()
{
    cout << "\n===== POLYMORPHISM =====\n";

    FreshProduce fresh;
    FrozenProduce frozen;

    Produce* ptr;

    ptr = &fresh;

    cout << "\nFresh Produce:\n";
    ptr->displayProduce();

    ptr = &frozen;

    cout << "\nFrozen Produce:\n";
    ptr->displayProduce();
}

// Dynamic memory
void dynamicMemoryDemo()
{
    cout << "\n===== DYNAMIC MEMORY =====\n";

    Produce* ptr = new FreshProduce();

    ptr->input();

    cout << "\nDisplaying through base pointer:\n";

    ptr->displayProduce();

    delete ptr;

    cout << "\nMemory released successfully!\n";
}

// Copy constructor
void copyConstructorDemo()
{
    cout << "\n===== COPY CONSTRUCTOR =====\n";

    Produce original;

    cout << "\nEnter original details:\n";
    original.input();

    Produce copied(original);

    cout << "\nOriginal:\n";
    original.displayProduce();

    cout << "\nCopied:\n";
    copied.displayProduce();
}

// Operator overloading
void operatorDemo()
{
    cout << "\n===== OPERATOR OVERLOADING =====\n";

    Produce p1, p2;

    cout << "\nEnter first produce:\n";
    cin >> p1;

    cout << "\nEnter second produce:\n";
    cin >> p2;

    cout << "\nFirst produce:\n" << p1;

    cout << "\nSecond produce:\n" << p2;

    if (p1 == p2)
        cout << "\nBatch IDs are equal.\n";
    else
        cout << "\nBatch IDs are different.\n";

    if (p1 != p2)
        cout << "Objects are not equal.\n";

    if (p1 < p2)
        cout << "First batch has less quantity.\n";
    else
        cout << "First batch has greater/equal quantity.\n";

    // Type conversion to float
    float q = p1;

    cout << "\nConverted quantity: "
         << q << " kg\n";
}

// Pointer demo
void pointerDemo(Produce batches[], int n)
{
    if (n == 0)
    {
        cout << "\nNo batch available!\n";
        return;
    }

    Produce* ptr = &batches[0];

    cout << "\n===== POINTER DEMO =====\n";

    ptr->displayProduce();
}

// ================= MAIN =================

int main()
{
    Produce batches[MAX_BATCHES];

    int n = loadBinaryFile(batches);

    Produce::totalBatches = n;

    cout << "\n======================================";
    cout << "\n FARM PRODUCE COLD-CHAIN TRACKER";
    cout << "\n======================================";

    cout << "\nLoaded batches: " << n << endl;

    int choice;

    do
    {
        cout << "\n\n========== MAIN MENU ==========\n";
        cout << "1. Add Batch\n";
        cout << "2. Display All Batches\n";
        cout << "3. Search Batch\n";
        cout << "4. Update Batch\n";
        cout << "5. Delete Batch\n";
        cout << "6. Read Text File\n";
        cout << "7. Read Binary File\n";
        cout << "8. Show Total Batches\n";
        cout << "9. Friend Function Demo\n";
        cout << "10. Pointer Demo\n";
        cout << "11. Inheritance and Polymorphism\n";
        cout << "12. Dynamic Memory Demo\n";
        cout << "13. Copy Constructor Demo\n";
        cout << "14. Operator Overloading Demo\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addBatch(batches, n);
                break;

            case 2:
                displayAll(batches, n);
                break;

            case 3:
                searchBatch(batches, n);
                break;

            case 4:
                updateBatch(batches, n);
                break;

            case 5:
                deleteBatch(batches, n);
                break;

            case 6:
                readTextFile();
                break;

            case 7:
                readBinaryFile();
                break;

            case 8:
                Produce::showTotalBatches();
                break;

            case 9:
                if (n > 0)
                    showTemperature(batches[0]);
                else
                    cout << "No batch available!\n";
                break;

            case 10:
                pointerDemo(batches, n);
                break;

            case 11:
                polymorphismDemo();
                break;

            case 12:
                dynamicMemoryDemo();
                break;

            case 13:
                copyConstructorDemo();
                break;

            case 14:
                operatorDemo();
                break;

            case 0:
                cout << "\nExiting program...\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);

    cout << "\nProgram ended successfully!\n";

    return 0;
}
