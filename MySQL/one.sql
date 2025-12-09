create DATABASE bank012;
use bank012;
CREATE TABLE Branch(
	branch_name CHAR(30) ,
	branch_city CHAR(30),
	assets int,
	PRIMARY KEY (Branch_name)
);
CREATE TABLE ACCOUNT012 (
    account_number char(10),
    branch_name char(30) NOT NULL,
    balance numeric(12.2),
    PRIMARY KEY (account_number),
    FOREIGN KEY (branch_name) REFERENCES branch(branch_name),
    CONSTRAINT chk_balance CHECK (balance >= 0)
);
CREATE TABLE Customer012(
    Customer_name char(20),
    Customer_street char(20),
    Customer_city char(20),
    PRIMARY KEY (Customer012_name)
);

CREATE TABLE Loan012(
    loan_number CHAR(30),
    branch_name CHAR(30),
    amount int,
    PRIMARY KEY (loan_number)
);
CREATE TABLE Borrower012(
    Customer012_name char(20),
    loan_number char(30),
    primary key(loan_number)
);

create table depositor012012(
    custoomer_name char(20),
    account_number char(30)
);
-- 插入branch表数据
insert into branch values('Downtown','Brooklyn','9000000');
insert into branch values('Perryridge','Horseneck','1700000'),
('Brighton','Brooklyn','7100000'),('Mianus','Horseneck','400000');
insert into branch values('Redwood','Palo Alto','2100000'),
('Round Hill','Horseneck','8000000');

-- 插入account012表数据
INSERT INTO Account012 VALUES 
('A-101','Downtown',500),
('A-215','Mianus',700),
('A-102','Perryridge',400),
('A-305','Round Hill',350),
('A-201','Brighton',900),
('A-217','Brighton',750),
('A-222','Redwood',700);

-- 插入Loan012表数据
INSERT INTO Loan012 VALUES ('L-11','Ronud Hill',900);
INSERT INTO Loan012 VALUES ('L-14','Downtown',1500);
INSERT INTO Loan012 VALUES ('L-15','Perryridge',1500);
INSERT INTO Loan012 VALUES ('L-16','Perryridge',1300);
INSERT INTO Loan012 VALUES ('L-17','Downtown',1000);
INSERT INTO Loan012 VALUES ('L-23','Redwood',2000);
INSERT INTO Loan012 VALUES ('L-93','Mianus',500);

-- 插入Customer012表数据
INSERT INTO Customer012 VALUES ('Adams','Spring','Pittfield');
INSERT INTO Customer012 VALUES ('Brooks','Senator','Brooklyn');
INSERT INTO Customer012 VALUES ('Curry','North','Rye');
INSERT INTO Customer012 VALUES ('Glenn','Sand Hill','Woodside');
INSERT INTO Customer012 VALUES ('Green','Walnut','Stamford');
INSERT INTO Customer012 VALUES ('Hayes','Main','Harrison');
INSERT INTO Customer012 VALUES ('Johnson','Alma','Palo Alto');
INSERT INTO Customer012 VALUES ('Jones','Main','Harrison');
INSERT INTO Customer012 VALUES ('Lindsay','Park','Pittsfield');
INSERT INTO Customer012 VALUES ('Smith','North','Rye');
INSERT INTO Customer012 VALUES ('Turner','Putnam','Stamford');
INSERT INTO Customer012 VALUES ('Williams','Nassau','Princeton');

-- 插入depositor012表数据
INSERT INTO depositor012 VALUEs ('Hayes','A-102');
INSERT INTO depositor012 VALUEs ('Johnson','A-101');
INSERT INTO depositor012 VALUEs ('Johnson','A-201');
INSERT INTO depositor012 VALUEs ('Jones','A-217');
INSERT INTO depositor012 VALUEs ('Lindsay','A-222');
INSERT INTO depositor012 VALUEs ('Smith','A-215');
INSERT INTO depositor012 VALUEs ('Turner','A-305');

-- 插入Borrower012表数据
INSERT INTO Borrower012 VALUES ('Adams','L-16');
INSERT INTO Borrower012 VALUES ('Curry','L-93');
INSERT INTO Borrower012 VALUES ('Hayes','L-15');
INSERT INTO Borrower012 VALUES ('Jackson','L-14');
INSERT INTO Borrower012 VALUES ('Jones','L-17');
INSERT INTO Borrower012 VALUES ('Smith','L-11');
INSERT INTO Borrower012 VALUES ('Smith','L-23');