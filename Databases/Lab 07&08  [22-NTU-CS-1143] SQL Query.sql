create database Lab07_08
--drop database Lab07_08

create table Productline_T
		(ProductLineID integer not null,
		ProductlineName varchar(50) not null,
		constraint proL_pk primary key (ProductLineID));
create table Customer_T
		(CustomerID integer not null,
		CustomerName varchar(50) not null,
		CustomerAddress varchar(100),
		CustomerCity varchar(50),
		CustomerState varchar(50),
		CustomerPostelCode integer,
		constraint cus_pk primary key (CustomerID));
create table Product_T
		(ProductID integer not null,
		ProductDecription varchar(50) ,
		ProductFinish varchar(50),
		ProductstdPrice money,
		ProductLineID integer,
		constraint pro_pk primary key (ProductID),
		constraint pro_fk foreign key(ProductLineID) references Productline_T(ProductLineID));
create table Order_T
		(OrderID integer not null,
		OrderDate date ,
		CustomerID integer,
		constraint ord_pk primary key (OrderID),
		constraint ord_fk foreign key (CustomerID)references Customer_T(CustomerID));
create table OrderLine_T
		(OrderID integer,
		ProductID integer,
		OrderQuantity integer,
		constraint ordL_pk primary key(OrderID,ProductID),
		constraint ordL_fk foreign key (OrderID)references Order_T(OrderID),
		constraint ordL_fk1 foreign key (ProductID)references Product_T(ProductID));

		select*from Productline_T;
		select*from Customer_T;
		select*from Product_T;
		select*from Order_T;
		select*from OrderLine_T;
