CREATE DATABASE Lab_11A
CREATE TABLE Customer_T
	(CustomerID int NOT NULL,
	 CustomerName varchar(26) NOT NULL,
	 CustomerAddress varchar(26),
	 CustomerCity varchar(26),
	 CustomerState varchar(26),
	 CustomerPostalCode varchar(26),
	 CONSTRAINT Customer_PK PRIMARY KEY (CustomerID));

	 
CREATE TABLE Order_T
	(OrderID int NOT NULL,
	 OrderDate varchar(100),
	 CustomerID int,
	 CONSTRAINT Order_PK PRIMARY KEY (OrderID),
	 CONSTRAINT Order_FK FOREIGN KEY (CustomerID) REFERENCES Customer_T(CustomerID));

CREATE TABLE ProductLine_T
	(ProductLineID int NOT NULL,
	 ProductLineName varchar (26),
	 CONSTRAINT ProductLine_PK PRIMARY KEY (ProductLineID));

CREATE TABLE Product_T
	(ProductID int NOT NULL,
	 ProductDescription varchar(26),
	 ProductFinsih varchar(26),
	 ProducttStandardPrice decimal,
	 ProductLineID int,
	 CONSTRAINT Product_PK PRIMARY KEY (ProductID),
	 CONSTRAINT Product_FK FOREIGN KEY (ProductLineID) REFERENCES ProductLine_T (ProductLineID));

CREATE TABLE OrderLine_T
	(OrderID int NOT NULL,
	 ProductID int NOT NULL,
	 OrderedQuantity int NOT NULL,
	 CONSTRAINT OrderLine_PK PRIMARY KEY (OrderID, ProductID),
	 CONSTRAINT OrderLine_FK FOREIGN KEY (ProductID) REFERENCES Product_T (ProductID));


INSERT INTO Customer_T(CustomerID, CustomerName, CustomerAddress, CustomerCity, CustomerState, CustomerPostalCode)
VALUES  (1, 'Contemporary Casuals', '1355 Hines Blvd', 'Gainesville', 'FL', 326012871 ),
		(2, 'Value Furniture', '15145 S.W.17th St.', 'Plano', 'TX', 750947743),
		(3, 'Home Furnishings', '1900 Allard Ave.', 'Albany', 'NY', 122091125),
		(4, 'Eastern Furniture', '1925 Beltline Rd.', 'Carteret', 'NU', 070083188),
		(5, 'Impressions', '5585 Westcott Ct.', 'Sacramento', 'CA', 942064056),
		(6, 'Furniture Gallery', '325 Flatiron Dr.', 'Boulder', 'CO', 805144432),
		(7, 'Period Furniture','394 Rainbow Dr.','Seattle','WA',979545589),
		(8, 'California Classics','816 Peach Rd.','Santa Clara','CA',969157754),
		(9, 'M and H Casual Furniture','3709 First Street','Clear Water','FL',346202314),
		(10, 'Seminole Interiors','2400 Rocky Point Dr.','Seminole','FL',846464423),
		(11, 'American Euro Lifestyles','2424 Missouri Ave N.','prospect Park','NU',075085621),
		(12, 'Battle Creek Furniture','324 Capitol Ave.SW','Battle Creek','MI',490153401),
		(13, 'Heritage Furnishings','66789 College Ave.','Carlisle','PA',170138834),
		(14, 'Kaneohe Homes','112 Kiowai St.','Kaneohe','HI',967442357),
		(15, 'Mountain Scenes','4132 Main Street','Ogden','UT',844034432);
		
INSERT INTO ProductLine_T(ProductLineID, ProductLineName)
VALUES  (1,'Cherry Tree'),
		(2, 'Scandinavia'),
		(3,'Country Look');

INSERT INTO Product_T(ProductID, ProductDescription,ProductFinsih,ProducttStandardPrice,ProductLineID)
VALUES  (1,'End Table','Cherry',175.00,1),
		(2,'Coffee Table','Natural Ash',200.00,2),
		(3,'Computer Desk','Natural Ash',375.00,2),
		(4,'Entertainment Center','Natural Maple',650.00,3),
		(5,'Writers Desk','Cherry',325.00,1),
		(6,'8-drawer desk','White Ash',750.00,2),
		(7,'Dining Table','Natural Ash',800.00,2),
		(8,'Computer Desk','Walnut', 250.00,3);

INSERT INTO Order_T(OrderID,OrderDate,CustomerID)
VALUES  (1001,'10/21/2010',1),
		(1002,'10/21/2010',8),
		(1003,'10/22/2010',15),
		(1004,'10/22/2010',5),
		(1005,'10/24/2010',3),
		(1006,'10/24/2010',2),
		(1007,'10/27/2010',11),
		(1008,'10/30/2010',12),
		(1009,'11/5/2010',4),
		(1010,'11/5/2010',1);

SELECT * FROM Customer_T

INSERT INTO OrderLine_T(OrderID,ProductID,OrderedQuantity)
VALUES  (1001,1,2),
		(1001,2,2),
		(1001,4,1),
		(1002,3,5),
		(1003,3,3),
		(1004,6,2),
		(1004,8,2),
		(1005,4,4),
		(1006,4,1),
		(1006,5,2),
		(1006,7,2),
		(1007,1,3),
		(1007,2,2),
		(1008,3,3),
		(1008,8,3),
		(1009,4,2),
		(1009,7,3),
		(1010,8,10);
	
CREATE DATABASE Lab_11B
CREATE TABLE Project
	  (PNO VARCHAR(50) NOT NULL,
	  Pname VARCHAR(50) NOT NULL,
	  Budget NUMERIC(11,0) NOT NULL,
	  CONSTRAINT P_pk PRIMARY KEY (PNO));
INSERT INTO Project
VALUES('P1','Surveys',150000),
('P2','Tex.Acc',135000),
('P3','C++',25000),
('P4','Database',31000);

SELECT *
FROM Project;

CREATE TABLE PAY
(
Title VARCHAR(50) NOT NULL,
Sal NUMERIC(11,0),
CONSTRAINT pay_pk PRIMARY KEY (Title));
INSERT INTO PAY
VALUES
('Analyst',48000),
('Engineer',20000),
('Programmer',55000);
SELECT *
FROM PAY;

CREATE TABLE Employee
(
ENO VARCHAR(50) NOT NULL,
Ename VARCHAR(50) NOT NULL,
Title VARCHAR(50) NOT NULL,
City VARCHAR(50) NOT NULL,
CONSTRAINT Emp_PK PRIMARY KEY (ENO),
	CONSTRAINT Emp_FK FOREIGN KEY (Title) REFERENCES PAY (Title));
INSERT INTO Employee
VALUES
    ('E1','Ali','Engineer','Lahore'),
	('E2','Ahmad','Analyst','Lahore'),
	('E3','Waqas','Engineer','Faisalabad'),
	('E4','Abdullah','Programmer','Multan'),
	('E5','Mansoor','Programmer','Lahore'),
	('E6','Shehraz','Analyst','Lahore'),
	('E7','Khubab','Engineer','Faisalabad'),
	('E8','Faraz','Engineer','Faisalabad');
SELECT *
FROM Employee;

CREATE TABLE ASG
(
   ENO VARCHAR(50) NOT NULL,
   PNO VARCHAR(50) NOT NULL,
   Resp VARCHAR(50) NOT NULL,
   CONSTRAINT ASG_pk PRIMARY KEY (ENO,PNO)
);
INSERT INTO ASG
VALUES 
    ('E1','P1','Management'),
	('E2','P1','Analysis'),
	('E2','P2','Analysis'),
	('E3','P3','Coding'),
	('E3','P4','Management'),
	('E6','P2','Coding'),
	('E8','P1','Analysis');
SELECT *
FROM ASG;




	