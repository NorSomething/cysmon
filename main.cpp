#include <iostream>
#include <bits/stdc++.h>


// to add :  disk read write, network usage, pretty output?

using namespace std;

class SYSMON {

  public:
    
    struct CpuTimes {
      long idle;
      long non_idle;
      long total;
    };

    struct MemInfo {
      long mem_total;
      long mem_available;
    };

    CpuTimes read_cpu_data(); 
    float calc_cpu_usage(CpuTimes prev, CpuTimes curr);

    MemInfo read_mem_data();
    float calc_mem_usage(MemInfo m); //memory is not time dependent like cpu usage

};

SYSMON::MemInfo SYSMON::read_mem_data() {

  string dest = "/proc/meminfo";
  /*MemTotal:       16384256 kB
  MemFree:          1023456 kB
  MemAvailable:    12345678 kB
  Buffers:           234567 kB
  Cached:           3456789 kB
  */

  // !!! proc files are not garuenteed to have same order


  ifstream file(dest);
  string data;
  long ma=0, mt=0;
  
  while (getline(file, data)) { //loops for every line
    
    if (data.rfind("MemTotal:", 0) == 0) {

      stringstream ss(data);
      string label; //only takes the label
      ss >> label >> mt;

    }

    if (data.rfind("MemAvailable:", 0) == 0) {

      stringstream ss(data);
      string label;
      ss >> label >> ma; //we need label because first thign is not a number

    }

    if (mt && ma)
      break; //exit after both are found

  }

  MemInfo m;
  m.mem_total = mt;
  m.mem_available = ma;

  return m;

}

float SYSMON::calc_mem_usage(MemInfo m) {

  float used = m.mem_total - m.mem_available;
  float mem_percent = (used/m.mem_total)*100;

  return mem_percent;

}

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

  file.close();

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

  while (true) {

    auto prev_c = p.read_cpu_data();

    auto m = p.read_mem_data();
    
    this_thread::sleep_for(chrono::seconds(1));

    auto current_c = p.read_cpu_data();

    float cpu_usage = p.calc_cpu_usage(prev_c, current_c);
    float mem_usage = p.calc_mem_usage(m);

    cout << "CPU Usage : " << cpu_usage << "%\n";
    cout << "Memory Usage : " << mem_usage << "%\n";

    cout << "\033[2J\033[H"; // escape seq for clearing screen and moving cursor to top left

  } 

  return 0;
}
