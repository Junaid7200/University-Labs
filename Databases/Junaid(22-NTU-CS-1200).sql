--CREATE DATABASE Junaid_1200;

create table Customer_T
(customerID int,
CustomerName varchar(30) not null,
CustomerAddress varchar(30) not null,
CustomerCity varchar(30) not null,
CustomerState varchar(30) not null,
CustomerPostelCode varchar(30) not null,
constraint Customer_pk primary key(customerID)); 

create table ProductLine_T
(ProductLineID int,
ProductLineName varchar(30) not null,
constraint ProductLine_pk primary key(ProductLineID)); 

create table Order_T
(OrderID int,
OrderDate date,
customerID int,
constraint Order_pk primary key(OrderID),
constraint Order_fk foreign key(customerID) references Customer_T(customerID));

create table Product_T
(ProductID int,
ProductDescription varchar(30) not null,
ProductFinish varchar(30) not null,
ProductStranderPrice money not null,
ProductLineID int,
constraint Product_pk primary key(ProductID),
constraint Product_fk foreign key(ProductLineID) references ProductLine_T(ProductLineID));

create table OrderLine_T
(OrderID int,
ProductID int,
OrderQuality int,
constraint orderlne_pk primary key(OrderID,ProductID)); 

insert into Customer_T
values (1,'Conteporary Casuals','1355 hins','Gainsvilla','FL','326012871'),
	   (2,'Value Furniture','15145 5.W. 17th St.','Plano','TX ','750947743'),
	   (3,'Home Furnishings','1900 Allard Ave.','Albany','NY','122091125'),
	   (4,'Easter Furiture','1925 Beltline Ro.','Carteret','NJ','070003188'),
	   (5,'Impressions','5565 Westcott Ct.','Sacramento','CA','942054056');

insert into ProductLine_T
values (1,'Cherry Tree'),
	   (2,'Scandinavia'),
	   (3,'Country look');

insert into Order_T
values (1001,'2010-10-21',1),
	   (1002,'2010-10-21',4),
	   (1003,'2010-10-13',1),
	   (1004,'2010-10-12',4),
	   (1005,'2010-10-12',5),
	   (1006,'2010-10-11',3),
	   (1007,'2010-10-12',4),
	   (1008,'2010-10-18',3),
	   (1009,'2010-10-26',2),
	   (1010,'2010-10-24',1);

insert into Product_T
values (1,'End Table','Cherry',175.00,1),
	   (2,'Coffee Table','Natural Ash',200.00,2),
	   (3,'Computer Desk','Natural Ash',375.00,2),
	   (4,'Entertainment Center','Natural Maple',650.00,3),
	   (5,'Writers Desk','Cherry',325.00,1),
	   (6,'8-Drawer Desk','White Ash',750.00,2),
	   (7,'Dining Table','Natural Ash',800.00,2),
	   (8,'Computer Desk','Walnut',250.00,3);

insert into OrderLine_T
values (1001,1,2),
	   (1001,2,4),
	   (1001,4,2),
	   (1002,3,5),
	   (1003,3,4),
	   (1004,6,6),
	   (1004,8,7),
	   (1005,4,8),
	   (1006,4,9),
	   (1006,1,3),
	   (1006,7,2),
	   (1007,4,1),
	   (1007,3,2),
	   (1008,5,2),
	   (1008,1,8),
	   (1009,4,9);

select *
from Customer_T;
select *
from ProductLine_T;
select *
from Order_T;
select *
from Product_T;
select *
from OrderLine_T;

select count(*)
from Order_T
where customerID>2;


select ProductID,count(*) AS totalproduct,AVG(ProductStranderPrice) AS Avgrprice
from Product_T
group by ProductID
having AVG(ProductStranderPrice)<300;


select ProductID,MIN(ProductStranderPrice) AS MinPrice,Max(ProductStranderPrice) AS MaxPrice
from Product_T
group by ProductID;


select ProductID,count(*) AS Totalproduct
from OrderLine_T
group by ProductID;


select ProductLineID,ProductFinish,count(*) AS Totalproduct
from Product_T
group by ProductLineID,ProductFinish;


select ProductID,OrderQuality,count(*) AS Totalproduct
from OrderLine_T
group by ProductID,OrderQuality;
