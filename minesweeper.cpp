#include <bits/stdc++.h>
#define ll long long
#include <windows.h>
#include <conio.h>
#include <limits>
using namespace std;


bool end_of = false;
int mines = 0, n = 0,lives = 0;
vector<vector<int>> true_map;
vector<vector<int>> outp_map;
vector<int> a {-1,0,1},b{-1,0,1};
  
int curx,cury;


void difficulty(){
  int difc = 0;
  cout<<"Difficulty options:\n";
  cout<<"1. Easy\n"<<"2. Medium\n"<<"3. Expert\n";
  cout<<"type difficulty (1 - 3) : ";
  cout<<flush;
  cin>>difc;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  bool ok = true;
  switch(difc){
    case 1:
      mines = 10;
      n = 9;
      lives = 5;
      break;
    
    case 2:
      mines = 40;
      n = 16;
      lives = 3;
      break;
    
    case 3:
      mines = 99;
      n = 24;
      lives = 1;
      break;
    case 4:
      mines = 800;
      n = 40;
      lives = 9;
      break;
    default:
      cout<<"Error: no difficulty given, try again\n";
      exit(0);
  }
  curx = n / 2;
  cury = n / 2;

}

void place_mines(){
  outp_map.resize(n,vector<int>(n,-1));
  true_map.resize(n,vector<int>(n,-1));

  vector<vector<bool>> occ(n,vector<bool>(n,false));
  int maxi = n * n - 1;
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<> dist(0,maxi);
  for(int i = 0; i < mines; ++i){
    int x = dist(gen);
    if(occ[x / n][x % n])--i;
    occ[x / n][x % n] = true;
    true_map[x / n][x % n] = -1;
  }
  
  for(int i = 0; i < n; ++i){
    for(int j = 0; j < n; ++j){
      if(occ[i][j])continue;
      int c = 0;
      for(int k = 0; k < 9; ++k){
        int new_i = i + a[k / 3];
        int new_j = j + a[k % 3];
        if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && occ[new_i][new_j])++c;
      }
      true_map[i][j] = c;
    }
  }

}

void recalculate(int x,int y){
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<> dist(0,n * n - 1);
  

  for(int k = 0; k < 9; ++k){
    int new_i = x + a[k / 3];
    int new_j = y + b[k % 3];
    //cout<<new_i<<" "<<new_j<<" ";
    if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && true_map[new_i][new_j] > 0)--true_map[new_i][new_j];
  }
  //cout<<endl;
  while(1){
    int z = dist(gen);
    if(true_map[z / n][z % n] == -1)continue;
    for(int k = 0; k < 9; ++k){
      int new_i = z / n + a[k / 3];
      int new_j = z % n + b[k % 3];
    //cout<<new_i<<" "<<new_j<<" ";
      if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && true_map[new_i][new_j] != -1 )++true_map[new_i][new_j];
    } 
    true_map[z / n][z % n] = -1;
    break;

  }
  true_map[x][y] = 0;
  for(int k = 0; k < 9; ++k){
    int new_i = x + a[k / 3];
    int new_j = y + b[k % 3];
   // cout<<new_i<<" "<<new_j<<" ";
    if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && true_map[new_i][new_j] == -1)++true_map[x][y];
  }
  cout<<endl;
}


void setColor(int color){
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


void printNum(int z){
  switch(z){
    case 0: setColor(3); break;
    case 1: setColor(1); break;
    case 2: setColor(2); break;
    case 3: setColor(4); break;
    case 4: setColor(5); break;
    case 5: setColor(6); break;
    case 6: setColor(8); break;
    case 7: setColor(9); break;
    case 8: setColor(10); break;
    default: setColor(15);
  }

  switch(z){
    case -3 : cout<<"+";break;
    case -2 : cout<<"f";break;
    case -1 : cout<<"■";break;
    default : cout<<z;break;
  }
  cout<<" ";
  cout<<flush;
  setColor(15);
}

void cout_map(){
  //string s;
  int c = 1;
  for(int i = 0; i < n; ++i){
    for(int j = 0; j < n; ++j){
      int z = outp_map[i][j];
      if(i == curx && j == cury)printNum(-3);
      else printNum(outp_map[i][j]);
     // s += ' ';
    }
    cout<<endl;
    //s += '\n';
  }
  //cout<<s;
}


void dfs_0(int x,int y){
  stack<pair<int,int>> st;
  st.push({x,y});
  while(!st.empty()){
    auto u = st.top();
    st.pop();
    //cout<<u.first<<" "<<u.second<<endl;
    outp_map[u.first][u.second] = true_map[u.first][u.second];
    if(outp_map[u.first][u.second] != 0)continue;

    for(int k = 0; k < 9; ++k){
      int new_i = u.first + a[k / 3];
      int new_j = u.second + b[k % 3];
      // cout<<new_i<<" "<<new_j<<" ";
      if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && outp_map[new_i][new_j] == -1){
        outp_map[new_i][new_j] = 0;
        st.push({new_i,new_j});
      }
    }
  }
}

void lossss(){
  for(auto x : true_map){
    for(auto z : x)printNum(z);
    cout<<endl;
  }
}


bool won(){
  int hidden = 0;

  for(auto &r : outp_map)
    for(auto &x : r)
      if(x == -1 || x == -2)
        hidden++;
  return hidden == mines;
}

int main() {
  system("chcp 65001 > null");
  ios_base::sync_with_stdio(0);
  cin.tie(0); 
  cout.tie(0);
  difficulty();
  place_mines();
  cout<<"pilin\n";
  bool game_end = false,first_move = true,mistake = false;


  cout << "\033[2J";
  while(!game_end){
    cout << "\033[H";
    cout_map();

    if(mistake)cout<<"mistake";
    cout<<endl;
    cout<<"Commands: enter(open), f(flag), q(quit), arrow keys to move\n";
    cout<<"lives: "<<lives<<endl;
    int key = _getch();

    if(key == 224){
      int arrow = _getch();
      switch(arrow){
        case 72:
          if(curx > 0)--curx;
          break;
        case 80:
          if(curx < n - 1)++curx;
          break;
        case 75:
          if(cury > 0)--cury;
          break;
        case 77:
          if(cury < n - 1)++cury;
      }
    }else if(key == 13){

      if(true_map[curx][cury] != 0 && first_move){
        cout<<"pilines\n";
        if(true_map[curx][cury] == -1)recalculate(curx,cury);
        for(int k = 0; k < 9; ++k){
          int new_i = curx + a[k / 3];
          int new_j = cury + b[k % 3];
          //cout<<new_i<<" "<<new_j<<" ";
          if(new_i < n && new_i >= 0 && new_j < n && new_j >= 0 && true_map[new_i][new_j] == -1)recalculate(new_i,new_j);
        }
      }
      if(true_map[curx][cury] == -1 && !first_move){
        --lives;
        mistake = true;
        if(lives == 0){
          cout<<"you lose,dummy\n";
          lossss();
          return 0;
        }
        continue;
      }
      if(true_map[curx][cury] == 0 && outp_map[curx][cury] == - 1){
        dfs_0(curx,cury);
      }else if(outp_map[curx][cury] == -1){
        outp_map[curx][cury] = true_map[curx][cury];
      }
      first_move = false;

      if(won())break;
      continue;
          
    }else if(key == 'f'){
      if(outp_map[curx][cury] == -1){
        outp_map[curx][cury]--;
      }else if(outp_map[curx][cury] == -2){
        outp_map[curx][cury]++;
      }
    }else if(key == 'q')return 0;
    mistake = false;
  }
  curx = -1;cury = -1; 
  system("cls");
  cout_map();
  cout<<"You won, lunamor\n";
  
}