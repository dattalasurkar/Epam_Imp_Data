use mydb;

SELECT name 
FROM sys.tables;

CREATE TABLE products(
product_code VARCHAR(20) PRIMARY KEY, 
product_name VARCHAR(200), 
price FLOAT, 
quantity_remaining INT,
quantity_sold INT);

INSERT INTO products(product_code, product_name, price, quantity_remaining,
quantity_sold)
values
('P1', 'iPhone 13 Pro Max', 1000, 5, 195),
('P2', 'Redmi Note Pro Max', 1000, 4, 200),
('P3', 'Samsung S4', 1000, 3, 300),
('P4', 'One Plus Pro', 1000, 7, 155);


SELECT * FROM products;

CREATE TABLE sales(
order_id INT PRIMARY KEY IDENTITY(1,1),
order_date DATE,
product_code VARCHAR(20) FOREIGN KEY (product_code) REFERENCES products(product_code),
quantity_ordered INT,
sale_price DECIMAL(10, 2),);



INSERT INTO sales ( order_date, product_code, quantity_ordered, sale_price)
VALUES
    ('2023-10-01', 'P1', 2, 61.00),    -- Two units of 'Product 1' at 30.50 each
    ('2023-10-02', 'P1', 1, 40.75),    -- One unit of 'Product 2' at 40.75
    ('2023-10-03', 'P1', 5, 125.00);   -- Five units of 'Product 3' at 25.00 each

SELECT * FROM sales;

CREATE INDEX CompositIndex ON products(product_code, product_name);

SELECT * FROM CompositIndex;

ALTER INDEX ALL ON products REBUILD;

UPDATE STATISTICS products CompositIndex;

EXEC sp_rename 'products.CompositIndex', 'IX_CompositIndex', 'INDEX';


EXEC sp_helpindex 'products';

SELECT * 
FROM sys.indexes 
WHERE object_id = OBJECT_ID('products');