#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

char companyName[100], companyAddress[200];     //Global variables

struct Employee {
    int id;
    char name[50], designation[50], department[30], phone[20], email[50], address[100];
};

struct Payroll {
    int empId, totalWorkingDays, leaves, paidDays;
    float basic, hra, conveyance, medical, otherAllowance;
    float epf, professionalTax, totalEarnings, totalDeductions, grossWages, netSalary;
};

void printBoth(FILE *fp, const char *fmt, ...) {
    va_list args; va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    va_start(args, fmt);
    vfprintf(fp, fmt, args);
    va_end(args);
}

void calcSalary(struct Payroll *p) {
    p->paidDays = p->totalWorkingDays - p->leaves;
    if (p->paidDays < 0) p->paidDays = 0;
    p->hra = 0.40f * p->basic;
    p->conveyance = 1600.0f;
    p->medical = 1250.0f;
    p->otherAllowance = 1650.0f;
    p->totalEarnings = p->basic + p->hra + p->conveyance + p->medical + p->otherAllowance;
    p->grossWages = p->totalEarnings;
    p->epf = 0.12f * p->basic;
    p->professionalTax = 200.0f;
    p->totalDeductions = p->epf + p->professionalTax;
    p->netSalary = p->totalEarnings - p->totalDeductions;
}

int empExists(int id) {
    FILE *fp = fopen("employee.dat", "rb");
    struct Employee e;
    if (!fp) return 0;
    while (fread(&e, sizeof(e), 1, fp) == 1)
        if (e.id == id) { fclose(fp); return 1; }
    fclose(fp);
    return 0;
}

int payExists(int id) {
    FILE *fp = fopen("payroll.dat", "rb");
    struct Payroll p;
    if (!fp) return 0;
    while (fread(&p, sizeof(p), 1, fp) == 1)
        if (p.empId == id) { fclose(fp); return 1; }
    fclose(fp);
    return 0;
}

int getEmployee(int id, struct Employee *e) {
    FILE *fp = fopen("employee.dat", "rb");
    if (!fp) return 0;
    while (fread(e, sizeof(*e), 1, fp) == 1)
        if (e->id == id) { fclose(fp); return 1; }
    fclose(fp);
    return 0;
}

void addEmployee() {
    FILE *fp = fopen("employee.dat", "ab");
    struct Employee e;
    if (!fp) { printf("\nError opening employee file!\n"); return; }

    printf("\nEnter Employee ID: "); scanf("%d", &e.id);
    if (empExists(e.id)) { printf("Employee ID already exists!\n"); fclose(fp); return; }

    printf("Enter Employee Name: "); scanf(" %[^\n]", e.name);
    printf("Enter Designation: "); scanf(" %[^\n]", e.designation);
    printf("Enter Department: "); scanf(" %[^\n]", e.department);
    printf("Enter Phone No.: "); scanf(" %[^\n]", e.phone);
    printf("Enter Email ID: "); scanf(" %[^\n]", e.email);
    printf("Enter Address: "); scanf(" %[^\n]", e.address);

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);
    printf("\nEmployee added successfully!\n");
}

void displayEmployees() {
    FILE *fp = fopen("employee.dat", "rb");
    struct Employee e;
    int found = 0;

    if (!fp) { printf("\nNo employee records found!\n"); return; }

    printf("\n==================== EMPLOYEE MASTER RECORDS ====================\n");
    while (fread(&e, sizeof(e), 1, fp) == 1) {
        found = 1;
        printf("\nEmployee ID   : %d\nName          : %s\nDesignation   : %s\nDepartment    : %s\nPhone No.     : %s\nEmail ID      : %s\nAddress       : %s\n",
               e.id, e.name, e.designation, e.department, e.phone, e.email, e.address);
        printf("---------------------------------------------------------------\n");
    }
    if (!found) printf("\nNo employee records found!\n");
    fclose(fp);
}

void searchEmployee() {
    int id; struct Employee e;
    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);

    if (getEmployee(id, &e)) {
        printf("\n================ EMPLOYEE FOUND ================\n");
        printf("Employee ID   : %d\nName          : %s\nDesignation   : %s\nDepartment    : %s\nPhone No.     : %s\nEmail ID      : %s\nAddress       : %s\n",
               e.id, e.name, e.designation, e.department, e.phone, e.email, e.address);
        printf("================================================\n");
    } else {
        printf("\nEmployee not found!\n");
    }
}

void addPayroll() {
    FILE *fp = fopen("payroll.dat", "ab");
    struct Payroll p;
    struct Employee e;

    printf("\nEnter Employee ID for payroll: ");
    scanf("%d", &p.empId);

    if (!getEmployee(p.empId, &e)) { printf("Employee ID not found! First add employee details.\n"); return; }
    if (payExists(p.empId)) { printf("Payroll record for this employee already exists!\n"); return; }

    printf("Enter Total Working Days: "); scanf("%d", &p.totalWorkingDays);
    printf("Enter Leaves: "); scanf("%d", &p.leaves);
    printf("Enter Basic Salary: "); scanf("%f", &p.basic);

    if (p.basic < 0) { printf("Basic salary cannot be negative!\n"); return; }

    calcSalary(&p);
    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("\nPayroll added successfully!\n");
}

void deleteEmployee() {
    FILE *fpEmp = fopen("employee.dat", "rb"), *tempEmp = fopen("temp_employee.dat", "wb");
    FILE *fpPay, *tempPay;
    struct Employee e; struct Payroll p;
    int id, found = 0;

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);

    if (!fpEmp || !tempEmp) { printf("\nNo employee records found!\n"); if (fpEmp) fclose(fpEmp); if (tempEmp) fclose(tempEmp); return; }

    while (fread(&e, sizeof(e), 1, fpEmp) == 1)
        if (e.id == id) found = 1;
        else fwrite(&e, sizeof(e), 1, tempEmp);

    fclose(fpEmp); fclose(tempEmp);

    if (!found) { remove("temp_employee.dat"); printf("\nEmployee not found!\n"); return; }

    remove("employee.dat"); rename("temp_employee.dat", "employee.dat");

    fpPay = fopen("payroll.dat", "rb");
    if (fpPay) {
        tempPay = fopen("temp_payroll.dat", "wb");
        if (!tempPay) { fclose(fpPay); printf("\nEmployee deleted, but error updating payroll records!\n"); return; }

        while (fread(&p, sizeof(p), 1, fpPay) == 1)
            if (p.empId != id) fwrite(&p, sizeof(p), 1, tempPay);

        fclose(fpPay); fclose(tempPay);
        remove("payroll.dat"); rename("temp_payroll.dat", "payroll.dat");
    }

    printf("\nEmployee and related payroll record deleted successfully!\n");
}

void generatePayslip() {
    FILE *fp = fopen("payroll.dat", "rb"), *out;
    struct Payroll p; struct Employee e;
    int id, found = 0;
    char fileName[50];

    printf("\nEnter Employee ID for payslip: ");
    scanf("%d", &id);

    if (!getEmployee(id, &e)) { printf("Employee not found!\n"); return; }
    if (!fp) { printf("\nNo payroll records found!\n"); return; }

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.empId == id) {
            found = 1;
            sprintf(fileName, "payslip_%d.txt", id);
            out = fopen(fileName, "w");
            if (!out) { printf("\nError creating payslip text file!\n"); fclose(fp); return; }

           fprintf(out, "\n==================== EMPLOYEE PAYSLIP ====================\n");
fprintf(out, "Company Name   : %s\n", companyName);
fprintf(out, "Company Address: %s\n", companyAddress);
fprintf(out, "----------------------------------------------------------\n");
fprintf(out, "Employee ID    : %d\n", e.id);
fprintf(out, "Employee Name  : %s\n", e.name);
fprintf(out, "Designation    : %s\n", e.designation);
fprintf(out, "Department     : %s\n", e.department);
fprintf(out, "Phone No.      : %s\n", e.phone);
fprintf(out, "Email ID       : %s\n", e.email);
fprintf(out, "Address        : %s\n", e.address);
fprintf(out, "----------------------------------------------------------\n");
fprintf(out, "Gross Wages    : %.2f\n", p.grossWages);
fprintf(out, "Leaves         : %d\n", p.leaves);
fprintf(out, "Working Days   : %d\n", p.totalWorkingDays);
fprintf(out, "Paid Days      : %d\n", p.paidDays);
fprintf(out, "----------------------------------------------------------\n");
fprintf(out, "Basic Salary   : %.2f\n", p.basic);
fprintf(out, "HRA            : %.2f\n", p.hra);
fprintf(out, "Conveyance     : %.2f\n", p.conveyance);
fprintf(out, "Medical        : %.2f\n", p.medical);
fprintf(out, "Other Allow.   : %.2f\n", p.otherAllowance);
fprintf(out, "EPF            : %.2f\n", p.epf);
fprintf(out, "Prof. Tax      : %.2f\n", p.professionalTax);
fprintf(out, "----------------------------------------------------------\n");
fprintf(out, "Total Earnings : %.2f\n", p.totalEarnings);
fprintf(out, "Total Deduct.   : %.2f\n", p.totalDeductions);
fprintf(out, "Net Salary     : %.2f\n", p.netSalary);
fprintf(out, "==========================================================\n");
            fclose(out);
            printf("\nPayslip has also been stored in file: %s\n", fileName);
            break;
        }
    }

    if (!found) printf("\nPayroll record not found for this employee!\n");
    fclose(fp);
}

int main() {
    int choice;

    printf("Enter Company Name: ");
    scanf(" %[^\n]", companyName);
    printf("Enter Company Address: ");
    scanf(" %[^\n]", companyAddress);

    do {
        printf("\n\n================ EMPLOYEE PAYROLL MANAGEMENT SYSTEM ================\n");
        printf("Company Name    : %s\n", companyName);
        printf("Company Address : %s\n", companyAddress);
        printf("1. Add Employee Master Record\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Add Payroll\n");
        printf("5. Delete Employee\n");
        printf("6. Generate Payslip\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: addPayroll(); break;
            case 5: deleteEmployee(); break;
            case 6: generatePayslip(); break;
            case 7: printf("\nExiting program...\n"); break;
            default: printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}