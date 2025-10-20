#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

struct Output {
  int64_t bill;
  enum Status { OK, INVALID_INPUT, WARNING } status;
};

Output calculateElectricityBill(int p, bool eBill, int customerType) {
  if (p < 0 || p > 10000) {
    return {-1, Output::INVALID_INPUT};
  }
  int64_t bill = 0;
  switch (customerType) {
  case 1:
    if (p >= 0 && p <= 50) {
      bill = p * 1500L;
    } else if (p >= 51 && p <= 200) {
      bill = (50 * 1500L) + ((p - 50) * 2500L);
    } else if (p > 200) {
      bill = (50 * 1500L) + (150 * 2500L) + ((p - 200) * 3000L);
    }
    break;
  case 2:
    if (p >= 0 && p <= 50) {
      bill = p * 2500L;
    } else if (p >= 51 && p <= 200) {
      bill = (50 * 2500L) + ((p - 50) * 3000L);
    } else if (p > 200) {
      bill = (50 * 2500L) + (150 * 3000L) + ((p - 200) * 3500L);
    }
    break;
  default:
    return {-1, Output::INVALID_INPUT};
  }

  // 2% discount
  if (eBill) {
    bill = bill * 98 / 100;
  }

  // 3% surcharge
  if (p > 2000) {
    bill = bill * 103 / 100;
  }

  if (p > 8000) {
    return {bill, Output::WARNING};
  }

  return {bill, Output::OK};
}

void test(const char *csvTestFile) {
  std::ifstream testFile(csvTestFile);
  if (!testFile) {
    std::cout << "Failed to open file: " << csvTestFile << '\n';
  }

  std::string line;
  getline(testFile, line);

  while (getline(testFile, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    std::string token;

    int caseNum, p, eBillInt, customerType;
    int64_t expectedBill;
    int expectedStatus;

    getline(ss, token, ',');
    caseNum = stoi(token);
    getline(ss, token, ',');
    p = stoi(token);
    getline(ss, token, ',');
    eBillInt = stoi(token);
    getline(ss, token, ',');
    customerType = stoi(token);

    getline(ss, token);
    if (!token.empty() && token.front() == '"') {
      token = token.substr(1, token.size() - 2);
    }

    size_t commaPos = token.find(',');
    expectedBill = stoll(token.substr(0, commaPos));
    expectedStatus = stoi(token.substr(commaPos + 1));

    Output result = calculateElectricityBill(p, eBillInt != 0, customerType);
    int64_t actualBill = result.bill;
    int actualStatus = result.status;

    bool ok = (actualBill == expectedBill && actualStatus == expectedStatus);
    if (ok) {
      std::cout << "[PASSED] Case " << caseNum << " -- bill: " << actualBill
                << ", status: " << actualStatus << '\n';
    } else {
      std::cout << "[FAILED] Case " << caseNum << " -- bill: " << actualBill
                << ", status: " << actualStatus
                << ", expected -- bill: " << expectedBill
                << ", status: " << expectedStatus << '\n';
    }
  }
}

int main() {
  test("test_cases.csv");
  return 0;
}
