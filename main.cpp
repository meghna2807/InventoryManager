#include<bits/stdc++.h>
using namespace std;

struct Item {
    int id;
    string name;
    double price;
    int quantity;
};

class Inventory {
    private:
    vector<Item> items;

    public:
    void addItem(int id,string name,double price,int quantity) {
        Item newItem = {id , name , price , quantity};
        items.push_back(newItem);
        sort(items.begin(),items.end(), [] ( const Item &a,const Item &b) {
            return a.id < b.id;
        });
    
    }    

        void printItem() {
            if(items.empty()) {
                cout<<"No product in Inventory"<<"\n";
                return;
            }

            for(const auto &item : items) {
                cout<<"ID: "<<item.id<<" | Name: "<<item.name<<" | Price: "<<item.price<<" | Quantity: "<<item.quantity<<"\n";
            }
        }

        Item* findItem(int id) {
            int low = 0;
            int high = items.size() - 1;

            while(low <= high) {
                int mid = low + (high - low)/2;

                if(items[mid].id == id) return &items[mid];

                else if(items[mid].id <  id) low = mid + 1;

                else high = mid - 1;
            }
            return nullptr;
        }

        bool updateItem(int id, string name, double price, int quantity) {
            Item* item = findItem(id);

            if(!item) return false;

            item->name = name;
            item->price = price;
            item->quantity = quantity;
            return true;
        }

        bool removeItem(int id) {
            Item* item = findItem(id);
            if(!item) return false;

            size_t index = item - &items[0];
            items.erase(items.begin() + index);
            return true;
        }

        bool saveToFile(const string &filename) {
            ofstream file(filename);

            if(!file) {
                cout<<"Error in opening file"<<"\n";
                return false;
            }

            if(items.empty()) {
                cout <<"No items to save"<<"\n";
                file <<" {\"inventory\": []}"<<"\n";
                file.close();
                return true;
            }

            file << "{"<<"\n";
            file << "  \"inventory\": [\n";
            for(size_t i=0 ; i < items.size() ; i++) {
                const auto &item = items[i];
                file << "    {\n";
                file << "      \"id\": " << item.id << ",\n";
                file << "      \"name\": \"" << item.name << "\",\n";
                file << "      \"price\": " << item.price << ",\n";
                file << "      \"quantity\": " << item.quantity << "\n";
                file << "    }";
                if (i != items.size() - 1) {
                    file << ",";
                    file << "\n";
                }
            }

            file << "  ]\n";
            file << "}\n";

            file.close();
            cout << "Products saved succesfully to" << filename <<"\n";
            return true;
        }
    
};

int main()
{
    int choice;
    Inventory inventory;

    do
    {
        std::cout << "\n--- Inventory Menu ---\n";
        std::cout << "1. Add Item\n";
        std::cout << "2. Update Item\n";
        std::cout << "3. Remove Item\n";
        std::cout << "4. Find Item\n";
        std::cout << "5. Print All Items\n";
        std::cout << "6. Save Inventory to File\n";
        std::cout << "7. Load Inventory from File\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int id, quantity;
            double price;
            std::string name;

            std::cout << "Enter Item ID: ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter Item Name: ";
            std::getline(std::cin, name);

            std::cout << "Enter Quantity: ";
            std::cin >> quantity;

            std::cout << "Enter Price: ";
            std::cin >> price;

            inventory.addItem(id, name, price, quantity);
            std::cout << "Item Added Successfully!\n";
            break;
        }

        case 2:
        {
            int id, quantity;
            double price;
            std::string name;

            std::cout << "Enter Item ID to update: ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            Item *item = inventory.findItem(id);
            if (!item)
            {
                std::cout << "Item not found.\n";
                break;
            }

            std::cout << "Enter new Name (leave blank to keep same): ";
            std::getline(std::cin, name);
            if (name.empty())
                name = item->name;

            std::cout << "Enter new Quantity (-1 to keep same): ";
            std::cin >> quantity;
            if (quantity == -1)
                quantity = item->quantity;

            std::cout << "Enter new Price (-1 to keep same): ";
            std::cin >> price;
            if (price == -1)
                price = item->price;

            inventory.updateItem(id, name, price, quantity);
            std::cout << "Item Updated Successfully!\n";
            break;
        }

        case 3:
        {
            int id;
            std::cout << "Enter Item ID to remove: ";
            std::cin >> id;

            bool removed = inventory.removeItem(id);
            if (removed)
                std::cout << "Item Removed Successfully!\n";
            else
                std::cout << "Item not found.\n";
            break;
        }

        case 4:
        {
            int id;
            std::cout << "Enter Item ID to find: ";
            std::cin >> id;

            Item *item = inventory.findItem(id);
            if (item)
            {
                std::cout << "Item Found: ";
                std::cout << "ID: " << item->id << ", Name: " << item->name
                          << ", Price: " << item->price << ", Quantity: " << item->quantity << "\n";
            }
            else
                std::cout << "Item not found.\n";
            break;
        }

        case 5:
        {
            inventory.printItem();
            break;
        }

        case 6:
        {
            std::string filename;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter filename to save: ";
            std::getline(std::cin, filename);

            bool saved = inventory.saveToFile(filename);
            std::cout << (saved ? "Inventory saved successfully.\n" : "Error saving inventory.\n");
            break;
        }

        }

    } while (choice != 0);

    std::cout << "Exiting program.\n";
    return 0;
}
