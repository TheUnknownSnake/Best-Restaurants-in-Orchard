#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <iomanip>

struct Place {std::string name, cuisine; double rating, reviews, score;};

int main()
{
    const std::string url = "https://docs.google.com/spreadsheets/d/e/2PACX-1vSA_qkgNUNVm51HpKcmOotnJGj5eWMFUawc9QrhUTf2erJDp8gL6XJ0GYyVneq1mAZSEOWhKVEZPOfr/pub?output=csv";
    const std::string path = "Best Restaurants in Orchard.csv";


    std::string command = "curl -f -s -S -L -o \"" + path + "\" \"" + url + "\"";
    //curl: A program that downloads things from the Internet
    // -f: Treat an error page from the website as a failure
    //-s : Silent, no progress bar
    //-S: Still show error message
    // -L Follow redirects if the link forwards elsewhere
    //-o: Save the download to the file name that follows
    if (std::system(command.c_str()) != 0)
        std::cout << "Download failed, trying the saved copy\n";

    std::ifstream file(path);
    if (!file) {
        std::cout << "Cannot open [" << path << "]\n";
        return 1;
    }

    std::string line;
    std::getline(file,line); //skip header

    std::vector<Place> places; //Creates an empty lists of restaurants
    double total = 0;
    while (std::getline(file,line)) //Reads the next row, repeating until there are none left
    {
        std::stringstream ss(line); //Takes the rows apart
        std::string name, venue, cuisine, rating, reviews;
        std::getline(ss,name,',');
        std::getline(ss,venue,',');
        std::getline(ss,cuisine,',');
        std::getline(ss,rating,',');
        std::getline(ss,reviews,',');
        places.push_back({name, cuisine, std::stod(rating), std::stod(reviews), 0}); //Adds restaurant to the list
        total += places.back().rating; //Adds up restaurant ratings
    }

    if (places.empty()) {
        std::cout << "No restaurants found\n";
        return 1;
    }

    double C = total/places.size(), m = 500; // m: weight of reviews -> min amt of reviews for the system to consider the restaurant rating
    for (auto& p : places)
        p.score = (p.reviews * p.rating + m * C)/(p.reviews + m); //(reviews * rating + weight * avg rating of restaurant)/(rest. review + weight) -> based off Bayesian average

    const int NO = 6, NAME = 47, TYPE = 24, NUM = 9;

    //Table Headings
    std::cout << "Best Restaurants in Orchard\n\n";
    std::cout << std::left << std::setw(NO) << "Rank"
              << std::setw(NAME) << "Restaurant"
              << std::setw(TYPE) << "Cuisine"
              << std::right << std::setw(NUM) << "Rating"
              << std::setw(NUM) << "Reviews"
              << std::setw(NUM) << "Score" << "\n";
    std::cout << std::string(NO + NAME + TYPE + 3 * NUM, '-') << "\n";


    std::sort(places.begin(), places.end(),
          [](const Place& a, const Place& b) {
              return a.score > b.score;
          });

    //Row Printings
    std::cout << std::fixed;
    for (size_t i = 0; i < places.size() && i < 10; ++i) {
        const Place& p = places[i];
        std::cout << std::left << std::setw(NO) << i + 1
                  << std::setw(NAME) << p.name.substr(0, NAME - 2)
                  << std::setw(TYPE) << p.cuisine.substr(0, TYPE - 2)
                  << std::right << std::setprecision(1) << std::setw(NUM) << p.rating
                  << std::setprecision(0) << std::setw(NUM) << p.reviews
                  << std::setprecision(2) << std::setw(NUM) << p.score << "\n";
    }
}
