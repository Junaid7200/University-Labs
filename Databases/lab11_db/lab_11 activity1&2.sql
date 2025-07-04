CREATE DATABASE LAB_11

--DROP DATABASE LAB_11





CREATE TABLE Customer_T
(CustomerID INT NOT NULL PRIMARY KEY,
CustomerName VARCHAR(50),
CustomerAddress VARCHAR(50),
CustomerCity VARCHAR(50),
CustomerState VARCHAR(50),
CustomerPostalCode INT,
);
INSERT INTO Customer_T
VALUES
     (1,'Contemporary Casuals','1355 S Hines Blvd','Gainesville','FL',326012871),
	 (2,'Value Furniture','15145 S.W.17th St.','Piano','TX',750947743),
	 (3,'Home Furnishings','1900 Allard Ave.','Albany','NY',122091125),
	 (4,'Eastern Furniture','1925 Beltline Rd.','Carteret','NU',070083188),
	 (5,'Impressions','5585 Westcott Ct.','Sacramento','CA',942064056),
	 (6,'Furniture Gallery','325 Flatinon Dr.','Boulder','CO',805144432),
	 (7,'Period Furniture','394 Rainbow Dr.','Seattle','WA',979545589),
	 (8,'California Classics','816 Peach Rd.','Santa Clara','CA',969157754),
	 (9,'M and H Casual Furniture','3709 First Street.','Cleanwater','FL',346202314),
	 (10,'Seminole Interiors','2400 Rocky Point Dr.','Seminole','FL',346464423),
	 (11,'American Euro Lifestyles','2424 Missouri Ave N.','Prospect Park','NU',075085621),
	 (12,'Battle Creek Furniture','345 Capital Ave.SW','Battle Creek','MI',490153401),
	 (13,'Heritage Furnishings','66789 College Ave.','Carlisle','PA',170138834),
	 (14,'Kaneohe Homes','112 Kiowai St.','Kaneohe','HI',967442537),
	 (15,'Mountain Scenes','4132 Main Street','Ogden','UT',844034432);


CREATE TABLE Order_T
(OrderID INT NOT NULL,
OrderDate Date ,
CustomerID INT,
CONSTRAINT Order_pk PRIMARY KEY (OrderID),
CONSTRAINT Order_fk FOREIGN KEY (CustomerID) REFERENCES Customer_T(CustomerID)
);
INSERT INTO Order_T
VALUES
     (1001,'10/21/2010',1),
	 (1002,'10/21/2010',8),
	 (1003,'10/22/2010',15),
	 (1004,'10/22/2010',5),
	 (1005,'10/24/2010',3),
	 (1006,'10/24/2010',2),
	 (1007,'10/27/2010',11),
	 (1008,'10/30/2010',12),
	 (1009,'11/5/2010',4),
	 (1010,'11/5/2010',1);


CREATE TABLE ProductLine_T
(ProductLineID INT NOT NULL,
ProductLineName VARCHAR(50),
CONSTRAINT ProdLine_pk PRIMARY KEY (ProductLineId)
);
INSERT INTO ProductLine_T
VALUES
     (1,'Cherry Tree'),
	 (2,'Scandinavia'),
	 (3,'Country Look');


CREATE TABLE Product_T
(ProductID INT NOT NULL,
ProductDescription VARCHAR(50),
ProductFinish VARCHAR(50),
ProductStandardPrice MONEY,
ProductLineID INT,
CONSTRAINT Product_pk PRIMARY KEY (ProductID),
CONSTRAINT Product_fk FOREIGN KEY (ProductLineID) REFERENCES ProductLine_T(ProductLineID)
);
INSERT INTO Product_T
VALUES
     (1,'End Table','Cherry',175.00,1),
	 (2,'Coffee Table','Natural Ash',200.00,2),
	 (3,'Computer Desk','Natural Ash',375.00,2),
	 (4,'Entermainment Center','Natural Mapple',675.00,3),
	 (5,'Writers Desk','Cherry',325.00,1),
	 (6,'8-Drawer Desk','White Ash',750.00,2),
	 (7,'Dining Table','Natural Ash',800.00,2),
	 (8,'Computer Desk','Walnut',250.00,3);


CREATE TABLE OrderLine_T
(OrderID INT NOT NULL,
ProductID INT NOT NULL,
OrderedQuantity INT,
CONSTRAINT OrderLine_pk PRIMARY KEY (OrderID,ProductID)
);
INSERT INTO OrderLine_T
VALUES
     (1001,1,2),
	 (1001,2,2),
	 (1001,4,1),
	 (1002,3,5),
	 (1003,3,3),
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









SELECT *
FROM OrderLine_T;
SELECT *
FROM Product_T;
SELECT *
FROM ProductLine_T;
SELECT *
FROM Order_T;
SELECT *
FROM Customer_T;
SELECT *
FROM Order_T













--------------------------------ACTIVITY 1-------------------------------



--query 1
SELECT CustomerID, CustomerName, CustomerAddress
FROM Customer_T
WHERE CustomerCity IN (select CustomerCity from Customer_T where CustomerName = 'Value Furniture' OR CustomerName = 'Mountain Scenecs') 


--query 2
SELECT OrderID
FROM Order_T
WHERE OrderDate = (SELECT OrderDate FROM Order_T WHERE OrderID = 1002)
  AND CustomerID = (SELECT CustomerID FROM Order_T WHERE OrderID = 1010);

--query 3
SELECT *
FROM Product_T
WHERE ProductStandardPrice = (SELECT MAX(ProductStandardPrice) FROM Product_T);

--query 4
SELECT ProductID, ProductDescription
FROM Product_T
WHERE ProductStandardPrice = (SELECT MIN(ProductStandardPrice) FROM Product_T)
GROUP BY ProductLineID 

--query 5
SELECT ProductDescription
FROM Product_T
WHERE ProductStandardPrice > (SELECT AVG(ProductStandardPrice) FROM Product_T)
  AND ProductFinish = 'Natural Ash';


  --query 6


SELECT ProductID, ProductDescription 
FROM Product_T
WHERE ProductID IN (select ProductID FROM OrderLine_T WHERE OrderID = 1001 OR OrderID = 1002)

--query 7
SELECT OrderID, OrderedQuantity
FROM OrderLine_T
WHERE ProductID NOT IN (SELECT ProductID FROM Product_T WHERE ProductDescription LIKE '%Desk%');

--query 8
SELECT ProductID, ProductDescription, ProductStandardPrice
FROM Product_T
WHERE ProductLineID = (Select ProductLineID from ProductLine_T where ProductLineName = 'Cherry Tree')

--query 9
SELECT CustomerID, CustomerName, CustomerCity
FROM Customer_T
WHERE CustomerID IN (SELECT CustomerID FROM Order_T WHERE OrderID IN (1004, 1008, 1010));

--query 10
SELECT CustomerID, CustomerName, CustomerCity
FROM Customer_T
WHERE CustomerID IN (SELECT CustomerID FROM Order_T WHERE OrderDate BETWEEN '2010-10-21' AND '2010-10-24');

--query 11
SELECT OrderID, OrderedQuantity, ProductID
FROM OrderLine_T
WHERE ProductID IN (SELECT ProductID FROM Product_T WHERE ProductFinish = 'White Ash');


--query 12
SELECT DISTINCT OrderID 
FROM OrderLine_T
WHERE ProductID IN (SELECT OrderLine_T.ProductID FROM Product_T,OrderLine_T WHERE Product_T.ProductID = OrderLine_T.ProductID AND ProductDescription LIKE '%Table');

--Query 13
SELECT CustomerID, CustomerName
FROM Customer_T
WHERE CustomerID IN (SELECT Customer_T.CustomerID FROM Customer_T, Order_T WHERE Customer_T.CustomerID = Order_T.CustomerID AND OrderDate != '10/21/2010');

--Query 14
SELECT ProductID, ProductDescription,ProducttStandardPrice
FROM Product_T
WHERE ProducttStandardPrice >ANY (SELECT ProducttStandardPrice FROM Product_T WHERE ProductDescription LIKE '%Desk%');

--Query 15
SELECT ProductID, ProductDescription, ProductFinsih
FROM Product_T
WHERE ProducttStandardPrice >ALL (SELECT ProducttStandardPrice FROM Product_T WHERE ProductDescription LIKE '%Desk%');

--Query 16
SELECT OrderID
FROM OrderLine_T
WHERE OrderedQuantity >ALL (SELECT OrderedQuantity FROM OrderLine_T WHERE OrderID NOT IN (1008,1007,1006));

--Query 17
SELECT CustomerID, CustomerName
FROM Customer_T
WHERE CustomerID IN (SELECT CustomerID FROM Order_T, OrderLine_T WHERE Order_T.OrderID = OrderLine_T.OrderID  AND OrderedQuantity = 10);

--Query 18
SELECT ProductID, ProductFinsih
FROM Product_T
WHERE ProductID IN (SELECT OrderLine_T.ProductID FROM Product_T, Order_T, OrderLine_T WHERE Order_T.OrderID = OrderLine_T.OrderID AND OrderLine_T.ProductID = Product_T.ProductID
AND OrderDate BETWEEN '10/24/2010' AND '11/05/2010');






--------------------------------ACTIVITY 2-------------------------------


--Query 19
UPDATE Project
SET Pname = 'Tax and Accounting'
WHERE Pname = 'Tex.Acc';
--Query 20
UPDATE Project
SET PNO = 'P20', Budget = 30000
WHERE PNO = 'P1';
--Query 21
UPDATE Employee
SET Title = (SELECT Title
				FROM EMPLOYEE
				WHERE Ename = 'Ahmad')
WHERE Ename = 'Mansoor';

--Query 22
UPDATE PAY 
SET Title = 'Developer'
WHERE Title = 'Programmer';

--Query 23
DELETE FROM Employee
WHERE ENO = 'E5';

--Query 24
DELETE FROM Project
WHERE Pname = 'Surveys';

--Query 25
DELETE FROM Employee
WHERE Title = 'Programmer';