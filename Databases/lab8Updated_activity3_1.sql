--query1
SELECT CustomerIDone, COUNT(OrderID) AS 'number of orders'
FROM Orders
GROUP BY CustomerIDone
HAVING COUNT(OrderID) > 2;


--query2
SELECT ProductLine, COUNT(*) AS NumProducts, AVG(ProductStandardPrice) AS AvgProductStandardPrice
FROM Product
GROUP BY ProductLine
HAVING AVG(ProductStandardPrice) < 300;


--query3
SELECT ProductLine, MIN(ProductStandardPrice) AS MinProductStandardPrice, MAX(ProductStandardPrice) AS MaxProductStandardPrice
FROM Product
GROUP BY ProductLine;



--query4
SELECT COUNT(*) AS NumProductsOrdered
FROM OrderLine;



--query5
SELECT ProductFinish, ProductLine, COUNT(*) AS NumProducts
FROM Product
GROUP BY ProductFinish, ProductLine;



--query6
SELECT ProductID, OrderedQuantity, COUNT(*) AS NumOrderLines
FROM OrderLine
GROUP BY ProductID, OrderedQuantity;
