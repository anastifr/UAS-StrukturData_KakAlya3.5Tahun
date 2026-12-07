#ifndef PACKAGE_HPP
#define PACKAGE_HPP

#include <string>
#include <vector>

struct Package {
    std::string id;
    std::string name;
    std::string category;
    long long cost;
};

extern std::vector<Package> packages;

void loadPackages();

void addPackage(const Package& p);

const std::vector<Package>& getPackages();

int packageCount();

void printPackages(const std::vector<Package>& list);

#endif
