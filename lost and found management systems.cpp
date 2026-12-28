#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <cctype>

using namespace std;

// ============================================================
// LOST AND FOUND MANAGEMENT SYSTEM
// C++17 | Console-based | No login or registration
// ============================================================

// SECTION I: Preprocessor directives, constants and data types
#define APP_NAME "LOST AND FOUND MANAGEMENT SYSTEM"
#define DATA_FILE "lost_found_records.txt"

const int MAX_MENU_OPTIONS = 5;
const int MAX_STAT_ROWS = 2;
const int MAX_STAT_COLS = 3;

// SECTION II: Structures, nested structures and typedef
typedef struct
{
    string phone;
    string email;
} ContactInfo;

struct Location
{
    string building;
    string room;
    string campusArea;
};

enum class ItemStatus
{
    LOST = 1,
    FOUND = 2,
    CLAIMED = 3
};

// SECTION IV: Abstract class
class Record
{
public:
    virtual void display() const = 0;
    virtual string recordType() const = 0;
    virtual ~Record() {}
};

// SECTION IV: Class, encapsulation, inheritance and polymorphism
class Item : public Record
{
private:
    int id;
    string name;
    string category;
    string description;
    string date;
    ItemStatus status;
    Location location;          // Nested structure
    ContactInfo contact;        // Structure used inside a class

    static int totalItems;       // Static data member

public:
    // Constructors
    Item()
    {
        id = 0;
        name = "";
        category = "";
        description = "";
        date = "";
        status = ItemStatus::LOST;
        location = {"", "", ""};
        contact = {"", ""};
        totalItems++;
    }

    Item(int itemId, const string &itemName, const string &itemCategory,
         const string &itemDescription, const string &itemDate,
         ItemStatus itemStatus, const Location &itemLocation,
         const ContactInfo &itemContact)
    {
        id = itemId;
        name = itemName;
        category = itemCategory;
        description = itemDescription;
        date = itemDate;
        status = itemStatus;
        location = itemLocation;
        contact = itemContact;
        totalItems++;
    }

    // Copy constructor
    Item(const Item &other)
    {
        id = other.id;
        name = other.name;
        category = other.category;
        description = other.description;
        date = other.date;
        status = other.status;
        location = other.location;
        contact = other.contact;
        totalItems++;
    }

    // Copy assignment operator (does not create a new object)
    Item &operator=(const Item &other)
    {
        if (this != &other)
        {
            id = other.id;
            name = other.name;
            category = other.category;
            description = other.description;
            date = other.date;
            status = other.status;
            location = other.location;
            contact = other.contact;
        }
        return *this;
    }

    // Destructor
    ~Item() override
    {
        totalItems--;
    }

    // this pointer
    void setName(const string &name)
    {
        this->name = name;
    }

    // Getters
    int getId() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    string getDescription() const { return description; }
    string getDate() const { return date; }
    ItemStatus getStatus() const { return status; }
    Location getLocation() const { return location; }
    ContactInfo getContact() const { return contact; }

    // Setters
    void setDescription(const string &value) { description = value; }
    void setLocation(const Location &value) { location = value; }
    void setContact(const ContactInfo &value) { contact = value; }
    void setStatus(ItemStatus value) { status = value; }

    string statusText() const
    {
        switch (status)
        {
        case ItemStatus::LOST: return "Lost";
        case ItemStatus::FOUND: return "Found";
        case ItemStatus::CLAIMED: return "Claimed";
        default: return "Unknown";
        }
    }

    // Runtime polymorphism: overriding virtual functions
    void display() const override
    {
        cout << "\n----------------------------------------\n";
        cout << "Item ID       : " << id << '\n';
        cout << "Name          : " << name << '\n';
        cout << "Category      : " << category << '\n';
        cout << "Description   : " << description << '\n';
        cout << "Date          : " << date << '\n';
        cout << "Status        : " << statusText() << '\n';
        cout << "Building      : " << location.building << '\n';
        cout << "Room          : " << location.room << '\n';
        cout << "Campus Area   : " << location.campusArea << '\n';
        cout << "Contact Phone : " << contact.phone << '\n';
        cout << "Contact Email : " << contact.email << '\n';
        cout << "----------------------------------------\n";
    }

    string recordType() const override
    {
        return "Campus Item";
    }

    // Static member function
    static int getTotalItems()
    {
        return totalItems;
    }

    // File handling helper
    string toFileLine() const
    {
        return to_string(id) + "|" + name + "|" + category + "|" +
               description + "|" + date + "|" +
               to_string(static_cast<int>(status)) + "|" +
               location.building + "|" + location.room + "|" +
               location.campusArea + "|" + contact.phone + "|" +
               contact.email;
    }

    friend void printItemSummary(const Item &item);
};

int Item::totalItems = 0;

// Friend function
void printItemSummary(const Item &item)
{
    cout << "ID: " << item.id
         << " | Name: " << item.name
         << " | Status: " << item.statusText() << '\n';
}

// SECTION II: Inline function
inline void printLine()
{
    cout << "========================================\n";
}

// SECTION I: Input functions using strings
string readText(const string &prompt)
{
    string value;
    cout << prompt;
    getline(cin, value);

    // Prevent the file delimiter from breaking saved records
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

int readInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// SECTION II: Call by value
void showWelcome(string title)
{
    printLine();
    cout << title << '\n';
    printLine();
}

// SECTION II: Call by reference
void increaseCounter(int &counter)
{
    counter++;
}

// SECTION II: Recursion
int recursiveCount(const vector<Item> &items, size_t index, ItemStatus wanted)
{
    if (index >= items.size())
        return 0;

    int current = (items[index].getStatus() == wanted) ? 1 : 0;
    return current + recursiveCount(items, index + 1, wanted);
}

// SECTION III: Function pointer type
typedef bool (*ItemComparator)(const Item &, const Item &);

bool compareByName(const Item &a, const Item &b)
{
    return a.getName() < b.getName();
}

bool compareById(const Item &a, const Item &b)
{
    return a.getId() < b.getId();
}

class LostFoundSystem
{
private:
    vector<Item> items;                 // STL vector
    list<int> recentItemIds;            // STL list
    set<string> categories;            // STL set
    map<int, string> statusIndex;       // STL map
    int nextId;
    int operationCount;

    // SECTION III: Pointer as a function argument
    void addRecentId(const int *newId)
    {
        if (newId != nullptr)
        {
            recentItemIds.push_front(*newId);
            if (recentItemIds.size() > 5)
                recentItemIds.pop_back();
        }
    }

    void rebuildIndexes()
    {
        categories.clear();
        statusIndex.clear();

        // Range-based for loop
        for (const Item &item : items)
        {
            categories.insert(item.getCategory());
            statusIndex[item.getId()] = item.statusText();
        }
    }

    // File error handling and parsing
    bool parseRecordLine(const string &line, Item &result)
    {
        string fields[11];
        stringstream ss(line);

        for (int i = 0; i < 11; i++)
        {
            if (!getline(ss, fields[i], '|'))
                return false;
        }

        try
        {
            int id = stoi(fields[0]);
            int statusNumber = stoi(fields[5]);

            if (statusNumber < 1 || statusNumber > 3)
                return false;

            Location loc = {fields[6], fields[7], fields[8]};
            ContactInfo contact = {fields[9], fields[10]};

            result = Item(id, fields[1], fields[2], fields[3], fields[4],
                          static_cast<ItemStatus>(statusNumber), loc, contact);
            return true;
        }
        catch (const exception &)
        {
            return false;
        }
    }

public:
    LostFoundSystem() : nextId(1001), operationCount(0)
    {
        loadFromFile();
    }

    ~LostFoundSystem()
    {
        saveToFile();
    }

    // Pointer return type: returns the address of an item
    Item *findById(int searchId)
    {
        for (Item &item : items)
        {
            if (item.getId() == searchId)
                return &item;
        }
        return nullptr;
    }

    const Item *findById(int searchId) const
    {
        for (const Item &item : items)
        {
            if (item.getId() == searchId)
                return &item;
        }
        return nullptr;
    }

    void addItem(ItemStatus initialStatus)
    {
        cout << "\nEnter item details\n";
        string name = readText("Item name: ");
        string category = readText("Category: ");
        string description = readText("Description: ");
        string date = readText("Date (DD-MM-YYYY): ");

        cout << "\nEnter location details\n";
        Location loc;
        loc.building = readText("Building: ");
        loc.room = readText("Room: ");
        loc.campusArea = readText("Campus area: ");

        cout << "\nEnter contact details\n";
        ContactInfo contact;
        contact.phone = readText("Phone: ");
        contact.email = readText("Email: ");

        // Data type conversion: nextId is an int, status is an enum
        Item newItem(nextId, name, category, description, date,
                     initialStatus, loc, contact);

        items.push_back(newItem);
        addRecentId(&nextId);
        nextId++;
        increaseCounter(operationCount);
        rebuildIndexes();

        cout << "\nItem added successfully. Assigned ID: "
             << items.back().getId() << '\n';
        saveToFile();
    }

    void viewAll() const
    {
        if (items.empty())
        {
            cout << "\nNo records available.\n";
            return;
        }

        cout << "\nTOTAL RECORDS: " << items.size() << '\n';

        // Iterator
        for (vector<Item>::const_iterator it = items.begin();
             it != items.end(); ++it)
        {
            it->display();
        }
    }

    void searchItem() const
    {
        cout << "\n1. Search by ID\n2. Search by name\n";
        int choice = readInt("Choose: ");

        if (choice == 1)
        {
            int searchId = readInt("Enter item ID: ");
            const Item *found = findById(searchId);

            if (found != nullptr)
            {
                // Dynamic allocation with new/delete.
                // delete is called immediately to prevent a memory leak.
                Item *preview = new Item(*found);
                preview->display();
                delete preview;
                preview = nullptr;
            }
            else
                cout << "Item not found.\n";
        }
        else if (choice == 2)
        {
            string searchName = readText("Enter item name: ");
            bool foundAny = false;

            for (const Item &item : items)
            {
                if (item.getName().find(searchName) != string::npos)
                {
                    item.display();
                    foundAny = true;
                }
            }

            if (!foundAny)
                cout << "No matching item found.\n";
        }
        else
        {
            cout << "Invalid search option.\n";
        }
    }

    void updateItem()
    {
        int searchId = readInt("Enter ID to update: ");
        Item *item = findById(searchId);

        if (item == nullptr)
        {
            cout << "Item not found.\n";
            return;
        }

        cout << "\n1. Update name\n2. Update description\n";
        cout << "3. Update location\n4. Update contact\n";
        int choice = readInt("Choose: ");

        switch (choice)
        {
        case 1:
            item->setName(readText("New name: "));
            break;
        case 2:
            item->setDescription(readText("New description: "));
            break;
        case 3:
        {
            Location loc;
            loc.building = readText("New building: ");
            loc.room = readText("New room: ");
            loc.campusArea = readText("New campus area: ");
            item->setLocation(loc);
            break;
        }
        case 4:
        {
            ContactInfo contact;
            contact.phone = readText("New phone: ");
            contact.email = readText("New email: ");
            item->setContact(contact);
            break;
        }
        default:
            cout << "Invalid option.\n";
            return;
        }

        increaseCounter(operationCount);
        rebuildIndexes();
        saveToFile();
        cout << "Item updated successfully.\n";
    }

    void deleteItem()
    {
        int searchId = readInt("Enter ID to delete: ");

        // find algorithm
        auto it = find_if(items.begin(), items.end(),
                          [searchId](const Item &item)
                          {
                              return item.getId() == searchId;
                          });

        if (it == items.end())
        {
            cout << "Item not found.\n";
            return;
        }

        items.erase(it);
        increaseCounter(operationCount);
        rebuildIndexes();
        saveToFile();
        cout << "Record deleted successfully.\n";
    }

    void claimItem()
    {
        int searchId = readInt("Enter the found item ID to claim: ");
        Item *item = findById(searchId);

        if (item == nullptr)
        {
            cout << "Item not found.\n";
            return;
        }

        if (item->getStatus() != ItemStatus::FOUND)
        {
            cout << "Only found items can be marked as claimed.\n";
            return;
        }

        item->setStatus(ItemStatus::CLAIMED);
        rebuildIndexes();
        saveToFile();
        cout << "Item status changed to CLAIMED.\n";
    }

    void sortItems()
    {
        cout << "\n1. Sort by name\n2. Sort by ID\n";
        int choice = readInt("Choose: ");

        // Function pointer passed as an argument
        ItemComparator comparator = nullptr;

        if (choice == 1)
            comparator = compareByName;
        else if (choice == 2)
            comparator = compareById;
        else
        {
            cout << "Invalid option.\n";
            return;
        }

        sort(items.begin(), items.end(), comparator);
        cout << "Records sorted successfully.\n";
        viewAll();
    }

    void showStatistics() const
    {
        int statistics[MAX_STAT_ROWS][MAX_STAT_COLS] = {{0, 0, 0}, {0, 0, 0}};

        // 2D array: rows represent record groups, columns represent statuses
        for (const Item &item : items)
        {
            int column = static_cast<int>(item.getStatus()) - 1;
            if (column >= 0 && column < MAX_STAT_COLS)
                statistics[0][column]++;
        }

        // Demonstration of an array of structures
        ContactInfo sampleContacts[2] = {
            {"Not displayed", "Not displayed"},
            {"Not displayed", "Not displayed"}
        };
        (void)sampleContacts;

        cout << "\n========== STATISTICS ==========\n";
        cout << "Lost items    : " << statistics[0][0] << '\n';
        cout << "Found items   : " << statistics[0][1] << '\n';
        cout << "Claimed items : " << statistics[0][2] << '\n';
        cout << "Total records : " << items.size() << '\n';
        cout << "Recursive count of lost items: "
             << recursiveCount(items, 0, ItemStatus::LOST) << '\n';
        cout << "Static live Item objects: " << Item::getTotalItems() << '\n';
        cout << "Operations performed: " << operationCount << '\n';

        cout << "\nCategories (set): ";
        for (set<string>::const_iterator it = categories.begin();
             it != categories.end(); ++it)
        {
            cout << *it << "  ";
        }

        cout << "\nRecent item IDs (list): ";
        for (int recentId : recentItemIds)
            cout << recentId << "  ";

        cout << "\nStatus index (map):\n";
        for (const auto &entry : statusIndex)
            cout << entry.first << " -> " << entry.second << '\n';

        cout << "================================\n";
    }

    void saveToFile() const
    {
        ofstream out(DATA_FILE);

        if (!out.is_open())
        {
            cerr << "Error: Could not open file for saving.\n";
            return;
        }

        for (const Item &item : items)
            out << item.toFileLine() << '\n';

        if (!out.good())
            cerr << "Error: A problem occurred while writing the file.\n";
        else
            cout << "Records saved to file.\n";

        out.close();
    }

    void loadFromFile()
    {
        ifstream in(DATA_FILE);

        if (!in.is_open())
        {
            // First run: file may not exist yet
            return;
        }

        string line;
        int largestId = 1000;

        while (getline(in, line))
        {
            if (line.empty())
                continue;

            Item loaded;
            if (parseRecordLine(line, loaded))
            {
                items.push_back(loaded);
                largestId = max(largestId, loaded.getId());
            }
            else
            {
                cerr << "Warning: Skipping an invalid record in data file.\n";
            }
        }

        if (in.bad())
            cerr << "Error: Failed while reading the data file.\n";

        nextId = largestId + 1;
        rebuildIndexes();
        in.close();
    }

    void showRecentRecords() const
    {
        if (recentItemIds.empty())
        {
            cout << "No recent records in this session.\n";
            return;
        }

        cout << "\nRecent IDs (this session):\n";
        for (int id : recentItemIds)
            cout << id << '\n';
    }
};

// SECTION I: Menu using switch, do-while and selection statements
void displayMenu()
{
    const string menuOptions[MAX_MENU_OPTIONS] = {
        "Add Lost Item",
        "Add Found Item",
        "View All Items",
        "Search Item",
        "Update Item"
    };

    printLine();
    cout << APP_NAME << '\n';
    printLine();

    // 1D array and range-based loop
    for (int i = 0; i < MAX_MENU_OPTIONS; i++)
        cout << i + 1 << ". " << menuOptions[i] << '\n';

    cout << "6. Delete Item\n";
    cout << "7. Claim Found Item\n";
    cout << "8. Sort Items\n";
    cout << "9. Statistics\n";
    cout << "10. Recent Records\n";
    cout << "0. Save and Exit\n";
    printLine();
}

// Test case overview (manual test cases)
void showTestCases()
{
    cout << "\nTEST CASE OVERVIEW\n";
    cout << "1. Add a lost item       -> Expected: record is stored\n";
    cout << "2. Add a found item      -> Expected: record is stored\n";
    cout << "3. Search existing ID    -> Expected: matching record shown\n";
    cout << "4. Search invalid ID     -> Expected: not-found message\n";
    cout << "5. Update existing item  -> Expected: changes are saved\n";
    cout << "6. Delete existing item  -> Expected: record is removed\n";
    cout << "7. Claim found item      -> Expected: status becomes claimed\n";
    cout << "8. Restart application   -> Expected: file records are loaded\n";
    cout << "9. Invalid menu choice  -> Expected: invalid-option message\n";
    cout << "10. Empty data file      -> Expected: program starts safely\n";
}

int main()
{
    try
    {
        LostFoundSystem system;
        showWelcome(APP_NAME);

        int choice;

        // do-while loop
        do
        {
            displayMenu();
            choice = readInt("Enter your choice: ");

            // Nested if and switch selection
            if (choice >= 0 && choice <= 10)
            {
                switch (choice)
                {
                case 1:
                    system.addItem(ItemStatus::LOST);
                    break;
                case 2:
                    system.addItem(ItemStatus::FOUND);
                    break;
                case 3:
                    system.viewAll();
                    break;
                case 4:
                    system.searchItem();
                    break;
                case 5:
                    system.updateItem();
                    break;
                case 6:
                    system.deleteItem();
                    break;
                case 7:
                    system.claimItem();
                    break;
                case 8:
                    system.sortItems();
                    break;
                case 9:
                    system.showStatistics();
                    break;
                case 10:
                    system.showRecentRecords();
                    break;
                case 0:
                    cout << "Thank you for using the system!\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
                }
            }
            else if (choice < 0)
            {
                cout << "Please enter a positive menu number.\n";
            }
            else
            {
                cout << "Choice is outside the menu range.\n";
            }

        } while (choice != 0);
    }
    catch (const exception &error)
    {
        cerr << "Unexpected error: " << error.what() << '\n';
    }

    return 0;
}
