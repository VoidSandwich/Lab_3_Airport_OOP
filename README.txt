## Лабораторная работа №3: Наследование, полиморфизм и шаблоны проектирования  

### На русском:  
1. Реализовать систему управления тарифами аэропорта с применением паттерна проектирования Strategy.  
2. Спроектировать иерархию классов с использованием наследования, полиморфизма и интерфейсных классов.  
3. Обеспечить обработку ошибок через механизм исключений и валидацию пользовательского ввода.  
4. Реализовать в классе «Аэропорт» методы добавления тарифов и поиска направления с максимальной стоимостью.  
5. Организовать текстовое меню для взаимодействия с системой и вывода результатов в форматированном виде.  

**Реализовано:** система управления тарифами с поддержкой фиксированных скидок через паттерн Strategy; текстовое меню с валидацией ввода (направления только из букв/дефисов, цены от 1 рубля); добавление/удаление тарифов; поиск самого дорогого направления с учётом скидок; расчёт средней стоимости; комплексная обработка исключений (std::invalid_argument, std::runtime_error); форматированный табличный вывод данных.  

---  

### In English:  
1. Implement an airport tariff management system using the Strategy design pattern.  
2. Design a class hierarchy utilizing inheritance, polymorphism, and interface classes.  
3. Provide error handling through exceptions and user input validation.  
4. Implement in the «Airport» class methods for adding tariffs and finding the direction with maximum cost.  
5. Organize a text menu for system interaction and formatted results output.  

**Implemented:** tariff management system with fixed discounts via Strategy pattern; text menu with input validation (destinations contain only letters/hyphens, prices from 1 RUB); adding/deleting tariffs; search for the most expensive route considering discounts; average cost calculation; comprehensive exception handling (std::invalid_argument, std::runtime_error); formatted tabular data output.