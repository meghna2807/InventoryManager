#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include "inventory.h"

struct Item
{
    int id;
    std::string name;
    double price;
    int quantity;
};

class Inventory
{
private:
    std::vector<Item> items;

public:
    void addItem(int id, std::string name, double price, int quantity)
    {
        Item newItem = {id, name, price, quantity};
        items.push_back(newItem);
        std::sort(items.begin(), items.end(), [](const Item &a, const Item &b)
                  { return a.id < b.id; });
    }

    void printItems()
    {
        for (const auto &item : items)
        {
            std::cout << "Id: " << item.id << " Name: " << item.name << " Price: " << item.price << " Quantity: " << item.quantity << std::endl;
        }
    }

    Item *findItem(int id)
    {
        int n = items.size();
        int low = 0;
        int high = n - 1;

        while (low <= high)
        {
            int mid = low + (high - low) / 2;

            if (items[mid].id == id)
                return &items[mid];

            else if (items[mid].id < id)
                low = mid + 1;

            else
                high = mid - 1;
        }
        return nullptr;
    }

    bool updateItem(int id, std::string name, double price, int quantity)
    {
        Item *item = findItem(id);
        if (!item)
            return false;
        item->name = name;
        item->price = price;
        item->quantity = quantity;
        return true;
    }

    bool removeItem(int id)
    {
        Item *item = findItem(id);
        if (!item)
            return false;
        size_t index = item - &items[0];
        items.erase(items.begin() + index);
        return true;
    }

    bool saveToFile(const std::string &inventory)
    {
        std::ofstream file(inventory);
        if (!file.is_open())
            return false;

        file << "[\n";
        for (size_t i = 0; i < items.size(); ++i)
        {
            file << "  {\"id\": " << items[i].id
                 << ", \"name\": \"" << items[i].name << "\""
                 << ", \"price\": " << items[i].price
                 << ", \"quantity\": " << items[i].quantity << "}";
            if (i < items.size() - 1)
                file << ",";
            file << "\n";
        }
        file << "]";
        file.close();
        return true;
    }

    bool loadFromFile(const std::string &inventory)
    {
        std::ifstream file(inventory);
        if (!file.is_open())
            return false;
        items.clear();

        std::string line;
        while (std::getline(file, line))
        {
            if (line == "[" || line == "]" || line == ",")
                continue;
            line.erase(std::remove(line.begin(), line.end(), '{'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '}'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '"'), line.end());

            int id = 0;
            std::string name;
            double price = 0.0;
            int quantity = 0;

            std::stringstream ss(line);
            std::string pair;

            while (std::getline(ss, pair, ','))
            {
                std::string key = pair.substr(0, pair.find(':'));
                std::string value = pair.substr(pair.find(':') + 1);

                value.erase(0, value.find_first_not_of(" \t"));
                key.erase(0, key.find_first_not_of(" \t"));

                if (key == "id")
                    id = std::stoi(value);
                else if (key == "name")
                    name = value;
                else if (key == "price")
                    price = std::stod(value);
                else if (key == "quantity")
                    quantity = std::stoi(value);
            }

            addItem(id, name, price, quantity);
        }
        file.close();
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

            std::cout << "Enter Item id: ";
            std::cin >> id;

            std::cin.ignore();
            std::cout << "Enter Item name: ";
            std::cin >> name;

            std::cin.ignore();
            std::cout << "Enter Item quantity: ";
            std::cin >> quantity;

            std::cin.ignore();
            std::cout << "Enter Item price: ";
            std::cin >> price;

            inventory.addItem(id, name, price, quantity);

            std::cout<<"Item Added\n";
            break;
        }

        case 2:
        {
            int id,quantity;
            double price;
            std::string name;

            std::cout<<"Enter Item id: ";
            std::cin>>id;

            Item* item = inventory.findItem(id);
            if(!item) {
                std::cout<<"The item"<<id<<"not found\n";
                break;
            }

            std::cin.ignore();
            std::cout<<"The new name: ";
            std::getline(std::cin,name);

            std::cout<<"Enter new quantity: ";
            std::cin>>quantity;

            std::cout<<"Enter new price";
            std::cin>>price;

            inventory.updateItem(id,name,price,quantity);

            std::cout<<"Item Updated\n";
            break;
        }

        case 3:
        {
            int id;
            std::cout<<"The item id to remove: ";
            std::cin>>id;

            bool removed = inventory.removeItem(id);
            if(removed) {
                std::cout<<"The item id"<<id<<"removed\n";
            }
            else{
                std::cout<<"The item id"<<id<<"not found\n";
            }
            break;
        }

        case 4:
        {
            int id;
            std::cout<<"The item id to Add: ";
            std::cin>>id;

            Item* item = inventory.findItem(id);
            if(item) {
                std::cout<<"The item id"<<id<<"found\n";
                std::cout<<"ID: "<<item->id<<", Name: "<<item->name<<", Price: "<<item->price<<", Quantity: "<<item->quantity<<"\n";
            }
            else {
                std::cout<<"The item id"<<id<<"not found\n";
            }
            break;
        }

        case 5:
        {
            std::cout<<"Inventory Items\n";
            inventory.printItems();
            break;
        }

        case 6:
        {
            std::string filename;
            std::cin.ignore();
            std::cout<<"Enter filename: ";
            std::getline(std::cin,filename);

            bool saved = inventory.saveToFile(filename);
            if(saved) {
                std::cout<<"Saved to"<<filename<<"\n";
            }
            else{
                std::cout<<"Error Saving to"<<filename<<"\n";
            }
            break;
        }

        case 7:
        {
            std::string filename;
            std::cin.ignore();
            std::cout<<"Enter filename: ";
            std::getline(std::cin,filename);

            bool load = inventory.loadFromFile(filename);
            if(load) {
                std::cout<<"Loaded from"<<filename<<"\n";
            }
            else{
                std::cout<<"Error Loading to"<<filename<<"\n";
            }
            break;
        }
        }
        
    } while (choice != 0);

    return 0;
}