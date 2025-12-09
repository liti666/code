CREATE DATABASE employ012;
USE employ012;
CREATE TABLE employee012(
    employee_name char(20),
    street char(20),
    city char(20),
    PRIMARY KEY (employee_name)
);
CREATE TABLE works012(
    employee_name char(20),
    company_name char(40),
    salary int,
    PRIMARY KEY (employee_name),
    FOREIGN KEY (employee_name) REFERENCES employee012(employee_name)
);
CREATE TABLE company012(
    company_name char(40),
    city char(20)
);
CREATE TABLE manages012(
    employee_name char(20),
    manager_name char(20),
    PRIMARY KEY (employee_name),
    FOREIGN KEY (employee_name) REFERENCES employee012(employee_name),
    FOREIGN KEY (manager_name) REFERENCES employee012(employee_name)
);
INSERT INTO employee012 VALUES
('John Smith', '123 Main St', 'New York'),
('Emily Johnson', '456 Oak Ave', 'Los Angeles'),
('Michael Brown', '789 Pine Rd', 'New York'),
('Sarah Davis', '321 Elm Ln', 'Chicago'),
('David Wilson', '654 Maple Dr', 'San Francisco'),
('Lisa Miller', '987 Cedar Ct', 'Los Angeles'),
('Robert Taylor', '135 Birch Way', 'Chicago'),
('Jennifer Lee', '246 Spruce Pl', 'Boston');

INSERT INTO works012 VALUES
('John Smith', 'First Bank Corporation', 12000),
('Emily Johnson', 'First Bank Corporation', 8500),
('Michael Brown', 'First Bank Corporation', 15000),
('Sarah Davis', 'Small Bank Corporation', 9000),
('David Wilson', 'Small Bank Corporation', 11000),
('Lisa Miller', 'Small Bank Corporation', 7500),
('Robert Taylor', 'Tech Solutions Inc.', 13000),
('Jennifer Lee', 'Global Trading Co.', 9500);

insert INTO company012 VALUES
('First Bank Corporation', 'New York'),
('First Bank Corporation', 'Chicago'),
('First Bank Corporation', 'Los Angeles'),
('Small Bank Corporation', 'New York'),
('Small Bank Corporation', 'San Francisco'),
('Small Bank Corporation', 'Los Angeles'),
('Tech Solutions Inc.', 'Chicago'),
('Global Trading Co.', 'Los Angeles'),
('Global Trading Co.', 'Boston');

INSERT INTO manages012 VALUES
('John Smith', 'Michael Brown'),
('Emily Johnson', 'Michael Brown'),
('Sarah Davis', 'David Wilson'),
('Lisa Miller', 'David Wilson'),
('Robert Taylor', 'Jennifer Lee');

SELECT * FROM employee012;
SELECT * FROM works012;
SELECT * FROM company012;
SELECT * FROM manages012;

/*找出所有在“First Bank Corporation”工作的所有雇员和城市。*/
SELECT  employee012.employee_name,employee012.city 
from employee012 
INNER join works012 on employee012.employee_name=works012.employee_name 
where works012.company_name='First Bank Corporation' ;

/*找出在“First Bank Corporation”工作且工资高于10000的所有雇员的姓名、街道和城市。*/
SELECT  employee012.employee_name,employee012.city,employee012.street 
from employee012 
INNER join works012 on employee012.employee_name=works012.employee_name 
where works012.company_name='First Bank Corporation' AND works012.salary>10000;

/*找出数据库中所有不为“First Bank Corporation”工作的雇员。*/
SELECT  employee012.employee_name 
from employee012 
INNER join works012 on employee012.employee_name=works012.employee_name 
where works012.company_name!='First Bank Corporation' ;

/*找出数据库中工资高于“Small Bank Corporation”的每个雇员的所有雇员。*/
SELECT employee_name from works012 
WHERE salary>(
    SELECT max(salary) 
    FROM works012
    WHERE company_name='Small Bank Corporation'
    );

/*假设一个公司可以在好几个城市有分部。找出位于“SmallBankCorporation”所有所在城市的所有公司。*/
SELECT  DISTINCT company012.company_name
FROM company012 
WHERE city IN(
    SELECT city FROM company012
    WHERE company_name='Small Bank Corporation');

/*找出雇员最多的公司。*/
SELECT COUNT(*)
FROM works012
where company_name='Small Bank Corporation';

SELECT COUNT(*)
FROM works012
where company_name='First Bank Corporation';

SELECT COUNT(*)
FROM works012
where company_name='Global Trading Co. ';

SELECT COUNT(*)
FROM works012
where company_name='Tech Solutions Inc.';


SELECT company_name 
FROM works012
GROUP BY company_name
HAVING count(*) = (
    SELECT MAX(company_count) 
    FROM (
        SELECT count(*) as company_count 
        FROM works012 
        GROUP BY company_name
    ) as counts
);
/*出平均工资高于“First Bank Corporation”平均工资的那些公司。*/
SELECT company_name 
FROM works012   
GROUP BY company_name
HAVING AVG(salary) > (
    SELECT AVG(salary) 
    FROM works012 
    WHERE company_name = 'First Bank Corporation'
);

/*修改数据库使“Jones”现在居住在“Newtown”市。*/
UPDATE employee012
SET city = 'Newtown'
WHERE employee_name = 'Jones';

/*3eonBmtco”所有工资不超过10)美元的经理增长10%的工资，对工资超过100 000美元的只增长 3%。*/
UPDATE works012
SET salary = salary * 1.1
WHERE company_name = 'First Bank Corporation' AND salary <= 10000;
UPDATE works012
SET salary = salary * 1.03
WHERE company_name = 'First Bank Corporation' AND salary > 10000;