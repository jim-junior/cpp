#include <iostream>
#include <vector>

/* REASONING QUESTION ANSWERS

Question 1: The algorithm would filter out deliveries less than or equal to 30 min and divide there count by the total count of all delivery times. My prediction is 65% empirical frequecy

Question 2: I am not sure, We dont have data so how can we begin to predict

*/

int main()
{

  std::vector<int> delivery_times = {
      22, 35, 18, 27, 45,
      31, 24, 19, 52, 26,
      30, 28, 33, 41, 15,
      29, 37, 21, 30, 25};

  int within_30_min = 0;

  for (const auto &delivery : delivery_times)
  {
    if (delivery <= 30)
    {
      within_30_min++;
    }
  }

  int total_observations = static_cast<int>(std::size(delivery_times));

  float empirical_freq = static_cast<float>(within_30_min) / total_observations;

  float percentage_emp_freq = empirical_freq * 100.0f;

  std::cout << "Total observations: " << total_observations << "\n";
  std::cout << "Event occurrences: " << within_30_min << "\n";
  std::cout << "Empirical frequency: " << empirical_freq << "\n";
  std::cout << "Percentage: " << percentage_emp_freq << "\n";

  return 0;
}