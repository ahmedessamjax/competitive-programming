#pragma once
#include <string>
#include <vector>

using namespace std;

class Book {
private:
  string ISBN;
  string title;
  string AuthorName;
  int numberOfPages;
  vector<string> pages;

public:
  Book();
  Book(string, string, string, int, vector<string>);
  int getNumberOfPages();
  string getBookTitle();
  void print();
};