#include<iostream>
#include<queue>
#include<algorithm>
#include<iomanip>
using namespace std;




void printGanttChart(const vector<tuple<int, int, int>>& process_execution) {
  if (process_execution.empty()) return;




  int max_time = 0;
  for (const auto& entry : process_execution) {
      max_time = max(max_time, get<2>(entry));
  }




  cout << "\nGantt Chart:\n";
  cout << "Time: ";
  for (int t = 0; t <= max_time; t++) {
      cout << setw(2) << t << " ";
  }
  cout << "\n";


  for (const auto& entry : process_execution) {
      int process = get<0>(entry);
      int start = get<1>(entry);
      int end = get<2>(entry);


      cout << "P" << setw(2) << process+1 << ": ";


      for (int t = 0; t < start; t++) {
          cout << "   ";
      }


      for (int t = start; t < end; t++) {
          cout << "---";
      }


      cout << "\n";
  }
}




void FCFS(){
  int n;
  cout<<"Enter total no. of Processes:";
  cin>>n;


  vector<pair<int,pair<int,int>>> vp;
  for(int i=0;i<n;i++){
      int BTime,ATime;
      cin>>ATime>>BTime;
      vp.push_back({i,{BTime,ATime}});
  }

  sort(vp.begin(),vp.end(),[](const pair<int,pair<int,int>> &a,const pair<int,pair<int,int>> &b){
      return a.second.second < b.second.second;
  });




  vector<tuple<int,int,int>> process_execution;
  vector<pair<int,pair<int,int>>> arr;




  int CTime = 0;
  int TatTime = 0;
  int WaitTime = 0;
  for(int i=0;i<n;i++){
      auto ele = vp[i];
      int process = ele.first;
      int BTime = ele.second.first;
      int ATime = ele.second.second;

      process_execution.emplace_back(process,CTime,CTime + BTime);

      CTime += BTime;
      int TATime = CTime - ATime;
      int WTime = TATime - BTime;
      TatTime += TATime;
      WaitTime += WTime;
      arr.push_back({process,{WTime,TATime}});
  }



  sort(arr.begin(),arr.end(),[](const pair<int,pair<int,int>> &a,const pair<int,pair<int,int>> &b){
      return a.first < b.first;
  });




  cout << "\nProcess\tWaiting Time\tTurnaround Time\n";
  for (int i = 0; i < n; i++) {
      cout << "P" << arr[i].first+1 << "\t"
           << arr[i].second.first << "\t\t"
           << arr[i].second.second << endl;
  }

  cout<<"\n \n";
  cout<<"Average TurnAround time in FCFS:"<<(double)TatTime / n << endl;
  cout<<"Avergae Waiting Time in FCFS:"<<(double)WaitTime / n <<endl;

  printGanttChart(process_execution);
}




struct Process {
  int id, arrivalTime, burstTime, remainingTime, waitingTime, turnaroundTime, completionTime;
};


void SJFPremptive(){

 int n;
 cout<<"Enter total no. of Processes:";
 cin>>n;


 vector<Process> vp(n);
 for(int i=0;i<n;i++){
     int BTime,ATime;
     cin>>ATime>>BTime;
     vp[i].id = i+1;
     vp[i].burstTime = BTime;
     vp[i].arrivalTime = ATime;
     vp[i].remainingTime = BTime;
 }


 vector<tuple<int,int,int>> process_execution;
 int completed = 0;
 int CTime = 0;
 while(completed < n){
  int idx = -1;
      for(int i=0;i<n;i++){
          if(vp[i].arrivalTime <= CTime && vp[i].remainingTime > 0 && (idx == -1 || vp[i].remainingTime < vp[idx].remainingTime)){
              idx = i;
          }
      }

      if(idx != -1){
          process_execution.emplace_back(vp[idx].id-1,CTime,CTime+1);
          vp[idx].remainingTime--;
          CTime++;
          if(vp[idx].remainingTime == 0){
              vp[idx].completionTime = CTime;
              vp[idx].turnaroundTime = CTime - vp[idx].arrivalTime;
              vp[idx].waitingTime = vp[idx].turnaroundTime - vp[idx].burstTime;
              completed++;
          }
      }
      else{
          CTime++;
      }
 }
 double totalWt=0,totalTAT=0;
 for(auto process:vp){
      totalWt += process.waitingTime;
      totalTAT += process.turnaroundTime;
      cout<<"P"<<process.id<<"\t"<<"CT:"<<process.completionTime<<"\t"<<"WT:"<<process.waitingTime<<"\t"<<"TAT:"<<process.turnaroundTime<<endl;
 }
 
  cout<<"\n \n";
  cout<<"Average TurnAround time in FCFS:"<<(double)totalTAT / n << endl;
  cout<<"Avergae Waiting Time in FCFS:"<<(double)totalWt / n <<endl;
 
 printGanttChart(process_execution);

}


void SJFNon_Premptive(){

  int n;
  cout<<"Enter total no. of Processes:";
  cin>>n;


  vector<Process> vp(n);
  vector<tuple<int, int, int>> process_execution;


  for(int i=0;i<n;i++){
      vp[i].id = i+1;
      cin>>vp[i].arrivalTime>>vp[i].burstTime;
  }


  sort(vp.begin(),vp.end(),[](Process a,Process b){
      return a.arrivalTime < b.arrivalTime;
  });


  int currentTime = vp[0].arrivalTime;
  vector<bool> completed(n,false);
  int completedCnt = 0;

  
  while(completedCnt < n){
   int idx = -1;
   int minBurst = 1e9;
   for(int i=0;i<n;i++){
       if(!completed[i] && vp[i].arrivalTime <= currentTime){
           if(vp[i].burstTime < minBurst){
               minBurst = vp[i].burstTime;
               idx = i;
           }
           else if(vp[i].burstTime == minBurst && vp[i].arrivalTime < vp[idx].arrivalTime){
               idx = i;
           }
       }
   }
   if(idx == -1){
       currentTime++;
       continue;
   }


   int startTime = currentTime;
   int endTIme = currentTime + vp[idx].burstTime;


   process_execution.emplace_back(vp[idx].id - 1,startTime,endTIme);


   currentTime += vp[idx].burstTime;
   vp[idx].completionTime = currentTime;
   vp[idx].turnaroundTime = vp[idx].completionTime - vp[idx].arrivalTime;
   vp[idx].waitingTime = vp[idx].turnaroundTime - vp[idx].burstTime;
   completed[idx] = true;
   completedCnt++;
  }
 
   cout << "ID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
   for (auto &p : vp) {
       cout << p.id << "\t" << p.arrivalTime << "\t" << p.burstTime << "\t" << p.completionTime
            << "\t\t" << p.turnaroundTime << "\t\t" << p.waitingTime << "\n";
   }


   printGanttChart(process_execution);


}


void Round_Robin(){


 int n,timeQuantum;
 cout<<"Enter total no. of Processes:";
 cin>>n;
 cout<<"Enter time quantum:";
 cin>>timeQuantum;




 vector<Process> vp(n);
 vector<tuple<int,int,int>> process_execution;
 for(int i=0;i<n;i++){
     int BTime,ATime;
     cin>>ATime>>BTime;
     vp[i].id = i+1;
     vp[i].burstTime = BTime;
     vp[i].arrivalTime = ATime;
     vp[i].remainingTime = BTime;
  }


  queue<int> q;
  int currentTime = 0;
  int completed = 0;
  vector<bool> inQueue(n,false);




  sort(vp.begin(),vp.end(),[](Process &a,Process &b){
   return a.arrivalTime < b.arrivalTime;
  });




  q.push(0);
  inQueue[0] = true;
  currentTime = vp[0].arrivalTime;




  while(!q.empty()){
   int idx = q.front();
   q.pop();


   int execStart = currentTime;
   int execTime = min(timeQuantum,vp[idx].remainingTime);


    process_execution.emplace_back(vp[idx].id - 1, execStart, execStart + execTime);
    currentTime += execTime;
    vp[idx].remainingTime -= execTime;


    if (vp[idx].remainingTime == 0) {
        completed++;
        vp[idx].completionTime = currentTime;
        vp[idx].turnaroundTime = vp[idx].completionTime - vp[idx].arrivalTime;
        vp[idx].waitingTime = vp[idx].turnaroundTime - vp[idx].burstTime;
    }


   for(int i=0;i<n;i++){
       if(!inQueue[i] && vp[i].arrivalTime <= currentTime && vp[i].remainingTime > 0){
           q.push(i);
           inQueue[i] = true;
       }
   }




   if(vp[idx].remainingTime > 0){
       q.push(idx);
   }




   if (q.empty()) {
       for (int i = 0; i < n; i++) {
           if (vp[i].remainingTime > 0) {
               q.push(i);
               inQueue[i] = true;
               currentTime = max(currentTime, vp[i].arrivalTime);
               break;
           }
       }
   }




   }


   sort(vp.begin(),vp.end(),[](Process a,Process b){
    return a.id < b.id;
   });


   cout << "\nID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
   for (const auto &p : vp) {
       cout << p.id << "\t" << p.arrivalTime << "\t" << p.burstTime << "\t" << p.completionTime
            << "\t\t" << p.turnaroundTime << "\t\t" << p.waitingTime << "\n";
   }


  printGanttChart(process_execution);


}




struct Process1 {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};


void PriorityScheduling() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;


    vector<Process1> processes(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter Burst Time, Arrival Time and Priority for Process " << i + 1 << ": ";
        cin >> processes[i].burstTime >> processes[i].arrivalTime >> processes[i].priority;
        processes[i].id = i;
    }


    vector<tuple<int, int, int>> gantt; // (process_id, start_time, end_time)
    vector<bool> done(n, false);
    int completed = 0, currentTime = 0;


    while (completed < n) {
        int idx = -1;
        int minPriority = 1e9;


        for (int i = 0; i < n; i++) {
            if (!done[i] && processes[i].arrivalTime <= currentTime) {
                if (processes[i].priority < minPriority ||
                   (processes[i].priority == minPriority &&  (idx == -1 || processes[i].arrivalTime < processes[idx].arrivalTime))){
                    minPriority = processes[i].priority;
                    idx = i;
                }
            }
        }


        if (idx == -1) {
            currentTime++;
        } else {
            int start = currentTime;
            currentTime += processes[idx].burstTime;
            int end = currentTime;
            gantt.emplace_back(idx, start, end);


            processes[idx].completionTime = end;
            processes[idx].turnaroundTime = end - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            done[idx] = true;
            completed++;
        }
    }


    // Output process table
    cout << "\nID\tArrival\tBurst\tPriority\tCompletion\tTurnaround\tWaiting\n";
    for (const auto& p : processes) {
        cout << p.id + 1 << "\t" << p.arrivalTime << "\t" << p.burstTime << "\t" << p.priority
             << "\t\t" << p.completionTime << "\t\t" << p.turnaroundTime << "\t\t" << p.waitingTime << "\n";
    }


    printGanttChart(gantt);
}



int main(){
  
  char ch;
  while(true){
    int choice;
    cout<<"1) FCFS"<<endl;
    cout<<"2) SJF Premptive"<<endl;
    cout<<"3) SJF non-Premptive"<<endl;
    cout<<"4) Round Robin"<<endl;
    cout<<"5) Priority Schedule"<<endl;
    cout<<"Enter choice:";
    cin>>choice;
    switch(choice){
        case 1:
            FCFS();
            break;
        case 2:
            SJFPremptive();
            break;
        case 3:
            SJFNon_Premptive();
            break;
        case 4:
            Round_Robin();
            break;
        case 5:
            PriorityScheduling();
            break;   
    }
    cout<<"Want to continue?(y/n):";
    cin>>ch;
    if(ch == 'n' || ch == 'N'){
        break;
    }
  }

  return 0;
}



