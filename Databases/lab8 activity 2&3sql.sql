SELECT CustomerIDone, COUNT(OrderID) AS NumOrders
FROM Orders
GROUP BY CustomerIDone
HAVING COUNT(OrderID) > 2;



SELECT ProductLineID, COUNT(*) AS NumProducts, AVG(ProductStandardPrice) AS AvgProductStandardPrice
FROM Product_T
GROUP BY ProductLineID
HAVING AVG(ProductStandardPrice) < 300;



SELECT ProductLineID, MIN(ProductStandardPrice) AS MinProductStandardPrice, MAX(ProductStandardPrice) AS MaxProductStandardPrice
FROM Product_T
GROUP BY ProductLineID;




SELECT COUNT(*) AS NumProductsOrdered
FROM OrderLine_T;




SELECT ProductFinish, ProductLineID, COUNT(*) AS NumProducts
FROM OrderLine_T
GROUP BY ProductFinish, ProductLineID;




SELECT ProductID, OrderQuantity, COUNT(*) AS NumOrderLines
FROM OrderLine_T
GROUP BY ProductID, OrderQuantity;
