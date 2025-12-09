#include "Product.h"
#include <iostream>


using namespace std;

Product::Product(int id, const string& category, const string& name, 
                 double price, const string& desc, int inventory)
    : m_id(id), m_category(category), m_name(name), 
      m_price(price), m_description(desc), m_inventory(inventory) {}

int Product::getId() const { return m_id; }
const string& Product::getName() const { return m_name; }
const string& Product::getCategory() const { return m_category; }
double Product::getPrice() const { return m_price; }
int Product::getInventory() const { return m_inventory; }

void Product::setName(const string& name) { m_name = name; }
void Product::setCategory(const string& cat) { m_category = cat; }
void Product::setPrice(double price) { m_price = price; }
void Product::setDescription(const string& desc) { m_description = desc; }
void Product::setInventory(int count) { m_inventory = count; }

void Product::display() const {
    cout << "------------------------------------------------" << endl;
    cout << "ID: " << m_id << " | 名称: " << m_name << " | 类别: " << m_category << endl;
    cout << "价格: ¥"  << m_price 
         << " | 库存: " << m_inventory << endl;
    cout << "描述: " << m_description << endl;
}