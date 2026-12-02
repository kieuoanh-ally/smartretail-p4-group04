#include <iostream>
#include <cctype>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Product 
{
    string id, name, category, brand;
    long long price = 0;
    double rating  = 0.0;
};

struct Inventory 
{
    string storeId, productId;
    int stock = 0;
};

struct Promotion 
{
    string promoId, productId;
    int percent = 0;
    int minQuantity = 0;
};

struct Feedback 
{
    string feedbackId, timestamp, storeId, productId;
    int npsScore = 0;
    string comment;
};

struct CartLine 
{
    int productIndex = -1;
    string productId, name;
    int quantity = 0;
    int promoIndex = -1; // -1 if no promotion applies
    long long linePrice = 0;
};

struct topicRule 
{
    string topic;
    vector<string> keywords;
};