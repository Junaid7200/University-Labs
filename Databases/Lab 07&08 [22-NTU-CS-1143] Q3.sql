insert into Customer_T
values (1,'Conteporary Casuals','1355 hins','Gainsvilla','FL',326012871),
	   (2,'Value Furniture','15145 5.W. 17th St.','Plano','TX ',750947743),
	   (3,'Home Furnishings','1900 Allard Ave.','Albany','NY',122091125),
	   (4,'Easter Furiture','1925 Beltline Ro.','Carteret','NJ',070003188),
	   (5,'Impressions','5565 Westcott Ct.','Sacramento','CA',942054056),
	   (6,'Furniture Gallery','325 Flatiron Dr.','Boulder','CO',805144432);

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


select ProductID,count(*) AS totalproduct,AVG(ProductstdPrice) AS Avgrprice
from Product_T
group by ProductID
having AVG(ProductstdPrice)<300;


select ProductID,MIN(ProductstdPrice) AS MinPrice,Max(ProductstdPrice) AS MaxPrice
from Product_T
group by ProductID;


select ProductID,count(*) AS Totalproduct
from OrderLine_T
group by ProductID;


select ProductLineID,ProductFinish,count(*) AS Totalproduct
from Product_T
group by ProductLineID,ProductFinish;


select ProductID,OrderQuantity,count(*) AS Totalproduct
from OrderLine_T
group by ProductID,OrderQuantity;