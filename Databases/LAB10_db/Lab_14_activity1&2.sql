CREATE DATABASE lab_14;


--DROP DATABASE lab_14;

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



-----------------------QUERY 1----------------------------
CREATE VIEW ExpensiveProducts AS
Select *
from Product_T
where ProductStandardPrice > 350

select * from ExpensiveProducts

-----------------------QUERY 2----------------------------

Update ExpensiveProducts
SET ProductStandardPrice = 900
Where ProductID = 7

-----------------------QUERY 3----------------------------

CREATE VIEW QueryThree AS
select *
from Customer_T
where CustomerState IN ('FL', 'NJ', 'CA')

select * from QueryThree

-----------------------QUERY 4----------------------------

DELETE FROM QueryThree WHERE CustomerID = 7

-----------------------QUERY 5----------------------------

CREATE VIEW QueryFive AS
select MIN(ProductStandardPrice) AS minPrice, MAX(ProductStandardPrice) AS maxPrice, AVG(ProductStandardPrice) AS avgPrice
from Product_T

select * from QueryFive

-----------------------QUERY 6----------------------------

select *
from QueryFive, Product_T

-----------------------QUERY 7----------------------------

CREATE VIEW QuerySeven AS
select p.ProductID AS P_ID, ol.ProductID AS OLP, p.ProductLineID AS PL, pl.ProductLineID AS PLID, ProductStandardPrice, ProductDescription, ProductFinish, OrderedQuantity
from Product_T p, ProductLine_T pl, OrderLine_T ol
where p.ProductLineID = pl.ProductLineID AND p.ProductID = ol.ProductID


drop view QuerySeven
select * from QuerySeven

-----------------------QUERY 8----------------------------

select OrderedQuantity, ProductDescription
from QuerySeven
where ProductDescription LIKE '%desk%'

-----------------------QUERY 9----------------------------
CREATE VIEW invoice AS
select C.CustomerID AS CID, O.OrderID AS OID, OL.ProductID AS OPID, ProductDescription, ProductFinish, ProductStandardPrice, CustomerName, CustomerAddress, CustomerCity, CustomerPostalCode
from Customer_T C, Order_T O, OrderLine_T OL, Product_T P
where C.CustomerID = O.CustomerID AND O.OrderID = OL.OrderID AND OL.ProductID = P.ProductID

drop view invoice
select * from invoice

-----------------------QUERY 10----------------------------
update invoice
set CustomerName = 'impression furniture'
where CustomerName = 'impressions'

-----------------------QUERY 11----------------------------

CREATE VIEW totalInvoice AS
select *
from invoice


-----------------------QUERY 12----------------------------
drop view QueryFive








-----------------------ACTIVITY 2----------------------------






CREATE TABLE SaleRep_T (
    AdRepNumber INT IDENTITY(9000, 1) PRIMARY KEY,
    LastName VARCHAR(50),
    FirstName VARCHAR(50),
    City VARCHAR(50)
);


INSERT INTO SaleRep_T (LastName, FirstName, City)
VALUES
    ('Febo', 'Jen', 'Crescent'),
    ('Martinson', 'Kyle', 'Newton'),
    ('Rogers', 'Elena', 'San Luis'),
    ('Febo', 'Niklas', 'Crescent'),
    ('Martinson', 'Margret', 'Newton');


select * from SaleRep_T


-----------------------QUERY 15----------------------------
CREATE SEQUENCE queryFifteen
    AS INT
    START WITH 9005
    INCREMENT BY 1;


-----------------------QUERY 16----------------------------
ALTER TABLE Order_T
ADD SerialNumber INT IDENTITY(1,1);

-----------------------QUERY 17----------------------------

CREATE PROCEDURE querySeventeen AS
begin 
select *
from Order_T
end

EXEC querySeventeen

-----------------------QUERY 18----------------------------
CREATE PROCEDURE queryEighteen AS
begin 
select *
from Product_T p, ProductLine_T pl
where p.ProductLineID = pl.ProductLineID
end

EXEC queryEighteen

-----------------------QUERY 19----------------------------

CREATE VIEW queryNineteenView AS
SELECT p.ProductLineID  AS PID, ProductDescription, ProductFinish, ProductStandardPrice, ProductLineName
FROM Product_T AS p
JOIN ProductLine_T AS pl ON p.ProductLineID = pl.ProductLineID;

drop view queryNineteenView

CREATE PROCEDURE queryNineteen AS
BEGIN
    select * from queryNineteenView
END;


EXEC queryNineteen
-----------------------QUERY 20----------------------------

CREATE PROCEDURE JoinCustomerAndOrderWithDateParameter
    @StartDate DATE,
    @EndDate DATE
AS
BEGIN
    SELECT *
    FROM Customer_T AS c
    JOIN Order_T AS o ON c.CustomerID = o.CustomerID
    WHERE o.OrderDate BETWEEN @StartDate AND @EndDate;
END;


EXEC JoinCustomerAndOrderWithDateParameter @StartDate = '2023-01-01', @EndDate = '2023-12-31'

-----------------------QUERY 21----------------------------

CREATE PROCEDURE FilterProductsByPriceRange
    @MinPrice MONEY,
    @MaxPrice MONEY
AS
BEGIN
    SELECT *
    FROM Product_T
    WHERE ProductStandardPrice BETWEEN @MinPrice AND @MaxPrice;
END;



EXEC FilterProductsByPriceRange @MinPrice = 100, @MaxPrice = 500;

-----------------------QUERY 22----------------------------


CREATE PROCEDURE FilterProductsByName
    @ProductNamePattern VARCHAR(50)
AS
BEGIN
    SELECT *
    FROM Product_T
    WHERE ProductDescription LIKE '%' + @ProductNamePattern + '%';
END;



EXEC FilterProductsByName @ProductNamePattern = 'Desk';



-----------------------QUERY 23----------------------------

CREATE PROCEDURE FilterCustomersByCity
    @City VARCHAR(50)
AS
BEGIN
    SELECT *
    FROM Customer_T
    WHERE CustomerCity = @City;
END;


EXEC FilterCustomersByCity @City = 'Gainesville';


-----------------------QUERY 24----------------------------

CREATE PROCEDURE JoinProductOrderLineAndCustomer AS
BEGIN
    SELECT c.CustomerName, o.OrderID, ol.OrderedQuantity, p.ProductDescription
    FROM Customer_T AS c
    JOIN Order_T AS o ON c.CustomerID = o.CustomerID
    JOIN OrderLine_T AS ol ON o.OrderID = ol.OrderID
    JOIN Product_T AS p ON ol.ProductID = p.ProductID;
END;



