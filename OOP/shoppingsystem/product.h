#pragma once
#include <string>

class Product {
public:
    // 构造函数
    Product(int id, const std::string& category, const std::string& name, 
            double price, const std::string& desc, int inventory);

    // Getters 
    int getId() const;
    const std::string& getName() const;
    const std::string& getCategory() const;
    double getPrice() const;
    int getInventory() const;

    // Setters 
    void setName(const std::string& name);
    void setCategory(const std::string& cat);
    void setPrice(double price);
    void setDescription(const std::string& desc);
    void setInventory(int count);

    // 显示详情
    void display() const;

private:
    int m_id;// 商品ID
    std::string m_category;// 商品类别
    std::string m_name;// 商品名称
    double m_price;// 商品价格
    std::string m_description;// 商品描述
    int m_inventory;        // 商品库存
};