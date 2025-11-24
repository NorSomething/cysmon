#include <iostream>
#include <bits/stdc++.h>

using namespace std;

int main() {
  
  string dest = "/proc/stat"; //proc stat has live kernal system info?
  /*
  user: 12345
  nice: 678
  system: 910
  idle: 111213
  iowait: 1415
  irq: 16
  softirq: 17
  steal: 0
  guest: 0
  guest_nice: 0
  */ // this is what the numbers after cpu stand for

  ifstream file(dest);
  string first_line;
  string word;

  int cpu_nums[10];

  getline(file, first_line);
  //cout << first_line[0] << "\n";
  int i=0;
  stringstream ss(first_line);
  while (ss >> word) {
    if (word == "cpu") {
      continue;
    }
    int x = stoi(word);
    cpu_nums[i] = x;
    i++;
  }

  /*for (int i = 0; i < sizeof(cpu_nums)/sizeof(cpu_nums[0]); i++) {
    cout << cpu_nums[i] << "\t";
  }*/

  // idle time = idle + iowait
  int cpu_idle_time1 = cpu_nums[3] + cpu_nums[4]; //all these are cumulative since boot 
  
  // non idle time = sum of rest
  int cpu_non_idle_time1 = cpu_nums[0] + cpu_nums[1] + cpu_nums[2] + cpu_nums[5] + cpu_nums[6] + cpu_nums[7];
  int cpu_total_time1 = cpu_idle_time1 + cpu_total_time1;

  this_thread::sleep_for(chrono::seconds(1));

  int cpu_idle_time2 = cpu_nums[3] + cpu_nums[4];
  int cpu_non_idle_time2 = cpu_nums[0] + cpu_nums[1] + cpu_nums[2] + cpu_nums[5] + cpu_nums[6] + cpu_nums[7];
  int cpu_total_time2 = cpu_idle_time2 + cpu_non_idle_time2;

  int idle_delta = cpu_idle_time2 - cpu_idle_time1;
  int total_delta = cpu_total_time2 - cpu_total_time1;
  
  float idle_fraction = float(idle_delta/total_delta);
  float busy_fraction = 1 - idle_fraction;
  float cpu_usage = 100 * busy_fraction;

  cout << "CPU Usage : " << cpu_usage;


  return 0;
}
