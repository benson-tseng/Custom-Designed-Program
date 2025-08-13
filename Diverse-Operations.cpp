#include <iostream>
#include <fstream>
#include <ctime>
#include <unistd.h> // 用於 sleep 和 usleep
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <cstdlib>

using namespace std;

// 每秒查詢系統時間
time_t frequentTimeQuery()
{
  return time(0);
}

// 模擬高 I/O 操作：日誌記錄
void highIOOperation(time_t timeNow,const char* message)
{
  FILE *logfile = fopen("system_log.txt", "a");
  if (logfile != nullptr)
  {
    fprintf(logfile, "Logging operation at time %ld\n", timeNow);
    fprintf(logfile, "Message: %s\n", message);
    fclose(logfile);
  }
}

// 網絡操作：連接到伺服器並發送訊息
const char* networkOperation(const char *serverIP, int port)
{
  const char *error = "Failed to send message!";

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0)
  {
    cerr << "Failed to create socket!" << endl;
    return error;
  }

  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  servaddr.sin_addr.s_addr = inet_addr(serverIP);

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
  {
    cerr << "Connection failed!" << endl;
    close(sockfd);
    return error;
  }

  const char *message = "Hello, this is a data sync operation!";
  long result = send(sockfd, message, strlen(message), 0);

  close(sockfd);
  if (result < 0)
  {
    return error;
  }
  else
  {
    return message;
  }
}

// 記憶體密集操作：模擬處理大型資料集（不使用 `vector`）
void memoryIntensiveOperation()
{
  const int ROWS = 1000;
  const int COLS = 100;

  // 動態分配二維陣列
  int **largeDataset = new int *[ROWS];
  for (int i = 0; i < ROWS; ++i)
  {
    largeDataset[i] = new int[COLS];
    for (int j = 0; j < COLS; ++j)
    {
      largeDataset[i][j] = rand();
    }
  }

  cout << "Large dataset created with " << ROWS << " rows." << endl;

  // 模擬處理
  long long sum = 0;
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLS; ++j)
    {
      sum += largeDataset[i][j];
    }
  }

  cout << "Processed dataset sum: " << sum << endl;

  // 釋放記憶體
  for (int i = 0; i < ROWS; ++i)
  {
    delete[] largeDataset[i];
  }
  delete[] largeDataset;
}

int main()
{

  for (int i = 0; i < 10; i++)
  {
    sleep(3);
    time_t timeNow = frequentTimeQuery();
    sleep(5);
    sleep(3);
    const char* message = networkOperation("127.0.0.1", 8080);
    sleep(5);
    sleep(3);
    highIOOperation(timeNow, message);
    sleep(5);
    sleep(3);
    memoryIntensiveOperation();
    sleep(5);
  }

  return 0;
}
