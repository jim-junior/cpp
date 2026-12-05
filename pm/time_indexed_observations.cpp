
#include <vector>
#include <iostream>

/*
 * Time-indexed observations

 Question 1: We can make 10 valid comparisons, we cannot use all 15 because the 15 are withing a 1 minute observation window but our requirement if a five minute window

Question 2: for each point it will validate if there is an obervation available 5 minutes after it, if it is it will calculate the change in prices, if these is an increase, it will record it as the event has occured, and then divid the total event count with the total number of 5 minute price changes.

*/

int main()
{
  std::vector<double> prices = {
      0.50, 0.52, 0.49, 0.48, 0.51,
      0.54, 0.50, 0.47, 0.53, 0.55,
      0.52, 0.49, 0.56, 0.58, 0.54};

  int event_count = 0;

  constexpr std::size_t horizon = 5;

  for (std::size_t i = 0; i + horizon < prices.size(); i++)
  {
    double current_price = prices[i];
    double future_price = prices[i + 5];

    double difference = future_price - current_price;

    if (difference > 0)
    {
      event_count++;
    }
  }

  double total_observations = static_cast<double>(std::size(prices));
  double valid_observations = total_observations - 5;
  double empirical_freq = static_cast<double>(event_count) / valid_observations;
  double percentage_emp_freq = empirical_freq * 100;

  std::cout << "Total price observations: " << total_observations << "\n";
  std::cout << "Valid comparisons: " << valid_observations << "\n";
  std::cout << "Positive price changes: " << event_count << "\n";
  std::cout << "Empirical frequency: " << empirical_freq << "\n";
  std::cout << "Percentage: " << percentage_emp_freq << "\n";

  return 0;
}