#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Product
{
    string id, name, category, brand;
    long long price = 0;
    double rating = 0.0;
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
    string feedbackId, timestamp, storeId, productId;   // productId "-" = about the store itself
    int npsScore = 0;
    string comment;
};

struct CartLine
{
    int productIndex = -1;
    string productId, name;
    int quantity = 0;
    int promoIndex = -1;   // -1 if no promotion applies
    long long linePrice = 0;
};

struct topicRule
{
    string topic;
    vector<string> keywords;
};

// doi sang chu thuong de khong phan biet hoa/thuong
string tolower(const string& str)
{
    string result = str;
    for (char& c : result)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

string toUpper(const string& str)
{
    string result = str;
    for (char& c : result)
    {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return result;
}

// =============================================================================
// findBestPromotion: find the best promotion for a product given its productId and quantity
// =============================================================================
int findBestPromotion(const vector<Promotion>& promotions, const string& productId, int quantity)
{
    int bestIdx = -1;
    string prodLower = tolower(productId);

    for (size_t i = 0; i < promotions.size(); ++i)
    {
        if (tolower(promotions[i].productId) == prodLower && quantity >= promotions[i].minQuantity)
        {
            if (bestIdx == -1 || promotions[i].percent > promotions[static_cast<size_t>(bestIdx)].percent)
            {
                bestIdx = static_cast<int>(i);
            }
        }
    }
    return bestIdx;
}

// =============================================================================
// calculateFinalPrice: calculate the final price for a product given its price, quantity, and promotion percent
// =============================================================================
long long calculateFinalPrice(long long price, int quantity, int percent)
{
    if (quantity <= 0 || price <= 0) return 0;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    return price * quantity * (100 - percent) / 100;
}


// =============================================================================
// quantityInCart: calculate the total quantity of a product in the cart
// =============================================================================
int quantityInCart(const vector<CartLine>& cart, const string& productId)
{
    int total = 0;
    for (size_t i = 0; i < cart.size(); i++)
    {
        if (cart[i].productId == productId) total += cart[i].quantity;
    }
    return total;
}

