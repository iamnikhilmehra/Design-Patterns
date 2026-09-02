# Design-Patterns
design patterns


| Operator | Used with             | Example                            |
| -------- | --------------------- | ---------------------------------- |
| `.`      | Object                | `service.send()`                   |
| `->`     | Pointer to object     | `service->send()`                  |
| `::`     | Class/namespace scope | `LogisticsFactory::getLogistics()` |


For example:
LogisticsService service;

service.send("Train");
//      ^
//      object → .

Pointer:
LogisticsService* service = new LogisticsService();

service->send("Train");
//      ^^
//      pointer → ->

static class Function:
LogisticsFactory::getLogistics("Train");
//               ^^
//               class → ::
