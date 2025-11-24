#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class SYSMON {

  public:
    struct CpuTimes {
      long idle;
      long non_idle;
      long total;
    };

    CpuTimes read_cpu_data(); 
    float calc_cpu_usage(CpuTimes prev, CpuTimes curr);

};

SYSMON::CpuTimes SYSMON::read_cpu_data() {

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

 
  CpuTimes t;
  t.idle = cpu_nums[3] + cpu_nums[4]; //all these are cumulative since boot 
  
  // non idle time = sum of rest
  t.non_idle = cpu_nums[0] + cpu_nums[1] + cpu_nums[2] + cpu_nums[5] + cpu_nums[6] + cpu_nums[7];
  t.total = t.idle + t.non_idle;

  return t;

}

float SYSMON::calc_cpu_usage(CpuTimes prev, CpuTimes curr) {

  int idle_delta = curr.idle - prev.idle;
  int total_delta = curr.total - prev.total;
  
  float idle_fraction = float(idle_delta)/float(total_delta);
  float busy_fraction = 1 - idle_fraction;
  float cpu_usage = 100 * busy_fraction;

  return cpu_usage;

}


int main() {
  
  SYSMON p;

  auto prev = p.read_cpu_data();
  
  this_thread::sleep_for(chrono::seconds(1));

  auto current = p.read_cpu_data();

  float cpu_usage = p.calc_cpu_usage(prev, current);

  cout << "CPU Usage : " << cpu_usage << "\n";


  return 0;
}
