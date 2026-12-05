#include <cstdint>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

// Qtn: Do short-term decreases in the YES contract price provide information about subsequent price increases?

/* QUESTIONS

MARKET RESEARCH REPORT
----------------------
Total price observations:
Valid observation windows:
Excluded observation windows:

OVERALL PRICE MOVEMENT
Positive five-minute changes:
Negative five-minute changes:
Unchanged prices:
Empirical frequency of positive changes:

FOLLOWING SIGNIFICANT DROPS
Number of significant drops:
Number followed by positive changes:
Empirical frequency:

WITHOUT SIGNIFICANT DROPS
Number of eligible observations:
Number followed by positive changes:
Empirical frequency:

COMPARISON
Difference in percentage points:

*/

struct PriceEntry
{
  int64_t timestamp;
  float price;
};

// Helper to strip leading and trailing quotes from a field like "\"1796397120\""
std::string stripQuotes(const std::string &s)
{
  if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
  {
    return s.substr(1, s.size() - 2);
  }
  return s;
}

std::vector<PriceEntry> parseCSV(const std::string &filename)
{
  std::vector<PriceEntry> entries;
  std::ifstream file(filename);
  if (!file.is_open())
  {
    std::cerr << "Error: Could not open " << filename << '\n';
    return entries;
  }

  std::string line;

  // 1. Skip the header row ("timestamp","price","resolution_seconds")
  std::getline(file, line);

  // 2. Read each data row
  while (std::getline(file, line))
  {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    std::string tsStr, priceStr;

    // Read first two comma-separated columns (ignores resolution_seconds)
    if (std::getline(ss, tsStr, ',') && std::getline(ss, priceStr, ','))
    {
      PriceEntry entry;
      entry.timestamp = std::stoll(stripQuotes(tsStr));
      entry.price = std::stof(stripQuotes(priceStr));
      entries.push_back(entry);
    }
  }

  return entries;
}

int main()
{
  std::vector<PriceEntry> data = parseCSV("data/btc_yes_price.csv");

  std::size_t total_observations = data.size();
  constexpr std::size_t horizon = 7;
  int valid_obsvn = 0;
  int drops_a = 0;
  int drop_w_inc = 0;
  int no_drop_total = 0;
  int no_drop_increment = 0;
  int positive_5_min_change = 0;
  int negative_5_min_change = 0;
  int unchanged = 0;

  for (int i = 0; i + horizon < total_observations; i++)
  {

    float t_2_price = data[i].price;
    float t_price = data[i + 2].price;
    float t5_price = data[i + 5].price;

    float min_2_change = t_price - t_2_price;
    float min_5_change = t5_price - t_price;

    if (min_5_change == 0)
    {
      unchanged++;
    }
    else if (min_5_change > 0)
    {
      positive_5_min_change++;
    }
    else if (min_5_change < 0)
    {
      negative_5_min_change++;
    }

    // check for event A: A significant preceding price decrease
    if (min_2_change <= -0.02)
    {
      drops_a++;
      if (min_5_change > 0)
      {
        drop_w_inc++;
      }
    }
    else
    {
      no_drop_total++;
      if (min_5_change > 0)
      {
        no_drop_increment++;
      }
    }

    valid_obsvn++;
  }

  float efopc = static_cast<float>(positive_5_min_change) / valid_obsvn;
  float effsd = static_cast<float>(drop_w_inc) / valid_obsvn;
  float efwsd = static_cast<float>(no_drop_increment) / valid_obsvn;

  std::cout << "MARKET RESEARCH REPORT\n";
  std::cout << "----------------------\n";
  std::cout << "Total price observations: " << total_observations << "\n";
  std::cout << "Valid observation windows: " << valid_obsvn << "\n";
  std::cout << "Excluded observation windows: " << horizon << "\n";
  std::cout << "\n";
  std::cout << "OVERALL PRICE MOVEMENT\n";
  std::cout << "Positive five-minute changes: " << positive_5_min_change << "\n";
  std::cout << "Negative five-minute changes: " << negative_5_min_change << "\n";
  std::cout << "Unchanged prices: " << unchanged << "\n";
  std::cout << "Empirical frequency of positive changes: " << efopc << "\n";
  std::cout << "\n";
  std::cout << "FOLLOWING SIGNIFICANT DROPS\n";
  std::cout << "Number of significant drops: " << drops_a << "\n";
  std::cout << "Number followed by positive changes: " << drop_w_inc << "\n";
  std::cout << "Empirical frequency: " << effsd << "\n";
  std::cout << "\n";
  std::cout << "WITHOUT SIGNIFICANT DROPS\n";
  std::cout << "Number of eligible observations: " << no_drop_total << "\n";
  std::cout << "Number followed by positive changes: " << no_drop_increment << "\n";
  std::cout << "Empirical frequency: " << efwsd << "\n";
  std::cout << "\n";
  std::cout << "COMPARISON\n";
  std::cout << "Difference in percentage points: " << (effsd - efwsd) << "\n";
  std::cout << "\n";

  return 0;
}