#ifndef MODELS_H
#define MODELS_H

#define MAX_DEPT     50
#define ID_LEN       16
#define IDCARD_LEN   20
#define NAME_LEN     64
#define LOCATION_LEN 64
#define ADDRESS_LEN  128
#define PHONE_LEN    32
#define DATE_LEN     11

#define RES_OK          0
#define RES_NOT_FOUND  -1
#define RES_DUPLICATE  -2
#define RES_INVALID    -3
#define RES_NO_MEMORY  -4
#define RES_RELATED    -5
#define RES_FILE_ERROR -6

typedef struct
{
    char deptId[ID_LEN];
    char name[NAME_LEN];
    char location[LOCATION_LEN];
    char phone[PHONE_LEN];
} Department;

typedef struct
{
    char empId[ID_LEN];
    char idCard[IDCARD_LEN];
    char name[NAME_LEN];
    char address[ADDRESS_LEN];
    char phone[PHONE_LEN];
    char deptName[NAME_LEN];
} Employee;

typedef struct
{
    char recordId[ID_LEN];
    char empId[ID_LEN];
    double basePay;
    double dutyPay;
    double allowance;
    double medicalInsurance;
    double bonus;
    double housingFund;
    double otherDeduction;
    char issueDate[DATE_LEN];
} SalaryRecord;

typedef struct
{
    int deptLoaded;
    int deptSkipped;
    int empLoaded;
    int empSkipped;
    int salaryLoaded;
    int salarySkipped;
} LoadReport;

typedef struct
{
    int success;
    int duplicate;
    int invalid;
    int missingDept;
} ImportReport;

#endif
