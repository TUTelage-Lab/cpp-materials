# Шаблони и ОО дизайн принципи

## 1. Шаблони

Шаблоните в C++ позволяват да се описват класове и функции, в които типът на данните е параметър. Така една
реализация може да се използва с различни типове, без кодът да се копира. Този подход се нарича **родово
програмиране**.

Типовете, използвани като аргументи на шаблон, не е необходимо да имат общ базов клас. Те трябва да поддържат
операциите, които се използват в шаблона. Например намирането на максимален елемент чрез `>` изисква типът да
поддържа тази операция.

### 1.1. Дефиниране на шаблон и създаване на обекти

Шаблонен клас се дефинира с ключовата дума `template`, последвана от списък с параметри. В декларацията
`template<class T>` името `T` означава типов параметър. Вместо `class` може да се използва и `typename`.

При създаване на обект се задава конкретният тип: например `ConfigValue<int>` или `ConfigValue<double>`. Това са
различни типове, получени от един и същ шаблон. Вътре в съответната реализация `T` се замества с подадения тип.

```mermaid
flowchart LR
    Template["Шаблон ConfigValue&lt;T&gt;<br/>Член-променлива: T value"]
    Template -->|T = int| IntClass["ConfigValue&lt;int&gt;<br/>Брой повторни опити"]
    Template -->|T = double| DoubleClass["ConfigValue&lt;double&gt;<br/>Време за изчакване"]
    Template -->|T = RetryPolicy| PolicyClass["ConfigValue&lt;RetryPolicy&gt;<br/>Политика за повторни опити"]
```

### Задача 1: типизирани настройки на HTTP клиент

HTTP клиент има настройки с различни типове: брой повторни опити, време за изчакване и политика за повторение
на заявките. Да се дефинира клас `ConfigValue<T>`, който съхранява вече зададена настройка и предоставя
константен достъп до нея. Класът не чете конфигурационен файл и не преобразува текст в стойности.

```cpp
#include <iostream>

template<class T>
class ConfigValue {
private:
    T value;
public:
    ConfigValue(const T &initialValue) : value(initialValue) {}
    const T &GetValue() const { return value; }
};

class RetryPolicy {
private:
    int maxAttempts;
    int delayMilliseconds;
public:
    RetryPolicy(int attempts, int delay)
        : maxAttempts(attempts), delayMilliseconds(delay) {}
    int GetMaxAttempts() const { return maxAttempts; }
    int GetDelayMilliseconds() const { return delayMilliseconds; }
};

int main()
{
    ConfigValue<int> retries(3);
    ConfigValue<double> timeoutSeconds(2.5);
    ConfigValue<RetryPolicy> retryPolicy(RetryPolicy(4, 200));

    std::cout << "Retries: " << retries.GetValue() << '\n';
    std::cout << "Timeout: " << timeoutSeconds.GetValue() << " s\n";
    std::cout << "Policy: " << retryPolicy.GetValue().GetMaxAttempts()
              << " attempts, " << retryPolicy.GetValue().GetDelayMilliseconds()
              << " ms delay\n";
    return 0;
}
```

**Резултати:**

```text
Retries: 3
Timeout: 2.5 s
Policy: 4 attempts, 200 ms delay
```

`GetValue()` е константна член-функция и връща константен псевдоним, без да копира съхранената стойност.
В този пример `RetryPolicy` не е необходимо да поддържа `>` — шаблонът използва само съхраняване и достъп до
стойност. Настройките са независими примери, а не реализация на HTTP клиент; правилата за допустимите им
стойности се проверяват от кода, който ги задава.

### 1.2. Шаблонен клас с повече типови параметри

Шаблонът може да приема повече от един тип. Всеки параметър се задава отделно, а аргументите се подават в реда
на декларацията. Например `ConfigEntry<std::string, int>` свързва текстов ключ с целочислена стойност.

### Задача 2: конфигурационен запис „ключ–стойност“

В конфигурацията на приложение ключът може да е текстово име или числов идентификатор, а стойността — число
или текст. Да се дефинира `ConfigEntry<Key, Value>` за един запис. Да се изведат настройки за порт на сървър
и път до лог файл. Това е отделен запис, а не контейнер с търсене по ключ.

```cpp
#include <iostream>
#include <string>

template<class Key, class Value>
class ConfigEntry {
private:
    Key key;
    Value value;
public:
    ConfigEntry(const Key &entryKey, const Value &entryValue)
        : key(entryKey), value(entryValue) {}

    void Show() const
    {
        std::cout << key << " = " << value << '\n';
    }
};

int main()
{
    ConfigEntry<std::string, int> port("server.port", 8080);
    ConfigEntry<int, std::string> logPath(101, "logs/app.log");
    port.Show();
    logPath.Show();
    return 0;
}
```

**Резултати:**

```text
server.port = 8080
101 = logs/app.log
```

За извикване на `Show()` двата типа трябва да поддържат извеждане чрез `<<` към `std::cout`.

### 1.3. Типов параметър и параметър стойност

Освен типове шаблонът може да приема и стойности. В `template<class T, int Size>` параметърът `T` е тип,
а `Size` е целочислена константа, известна по време на компилация.

`CSamples<double, 10>` означава клас с масив от най-много 10 елемента от тип `double`. Капацитетът на масива
и броят на действително записаните елементи са различни величини.

### Задача 3: статистика на HTTP заявки с фиксиран капацитет

При наблюдение на уеб сървър се записват броят на заявките за всяка минута (`int`) и времената за отговор в
милисекунди (`double`). Да се дефинира клас `CSamples<T, Size>` за снимка на тези измервания и намиране на
най-голямата стойност. Един и същ алгоритъм да намира най-натоварената минута и най-бавния отговор.

Конструкторът да запазва първите `Size` елемента, ако подаденият брой е по-голям от капацитета. Това е
ограничена снимка на данни, не кръгов буфер и не механизъм за непрекъснато събиране на метрики.
Член-функцията `Max()` да бъде дефинирана извън декларацията на класа.

```cpp
#include <iostream>
#include <stdexcept>

template<class T, int Size>
class CSamples {
    static_assert(Size > 0, "Size must be positive");
private:
    T m_Values[Size];
    int m_Count;
public:
    CSamples(const T values[], int count)
    {
        if (count < 0 || (count > 0 && values == nullptr)) {
            throw std::invalid_argument("Invalid input array");
        }
        m_Count = count < Size ? count : Size;
        for (int i = 0; i < m_Count; i++) {
            m_Values[i] = values[i];
        }
    }

    T Max() const;
};

template<class T, int Size>
T CSamples<T, Size>::Max() const
{
    if (m_Count == 0) {
        throw std::logic_error("No elements");
    }

    T maximum = m_Values[0];
    for (int i = 1; i < m_Count; i++) {
        if (m_Values[i] > maximum) {
            maximum = m_Values[i];
        }
    }
    return maximum;
}

int main()
{
    int requestsPerMinute[] = {120, 80, 250, 150};
    double responseMilliseconds[] = {12.5, 40.0, 22.5};

    CSamples<int, 10> traffic(requestsPerMinute, 4);
    CSamples<double, 10> latency(responseMilliseconds, 3);

    std::cout << "Peak traffic: " << traffic.Max() << " requests/min\n";
    std::cout << "Slowest response: " << latency.Max() << " ms\n";
    return 0;
}
```

**Резултати:**

```text
Peak traffic: 250 requests/min
Slowest response: 40 ms
```

При дефиниране на член-функция извън класа се повтаря списъкът с шаблонни параметри, а името на класа се
записва като `CSamples<T, Size>`. Дефинициите трябва да са видими там, където шаблонът се използва — обикновено
декларацията и дефинициите се поставят в един заглавен файл.

**Забележки:**

- В тази реализация `T` трябва да позволява създаване без аргументи, копиране и присвояване, а за `Max()` — сравнение
  чрез `>`.
- Конструкторът копира данните: последваща промяна на входния масив не променя обекта.
- Подателят трябва да осигури достатъчно елементи във входния масив; параметърът `count` не проверява реалния му размер.
- При празен масив няма максимален елемент. Затова `Max()` хвърля изключение, вместо да чете невалидна стойност.

## 2. ОО дизайн принципи и релации между класовете

При обектно-ориентирания дизайн трябва да се определят не само класовете, но и връзките между тях. Четири
основни релации са **асоциация**, **агрегация**, **композиция** и **генерализация**. UML диаграмите показват
тези връзки независимо от конкретния програмен език.

### 2.1. Асоциация (association)

Асоциацията е най-общата форма на връзка между класове. Обектите взаимодействат като отделни участници:
един обект знае за съществуването на друг и използва негови функции. Тя сама по себе си не означава
притежание или зависимост на жизнения цикъл. В C++ може да се реализира чрез псевдоним или указател.

Например обработчик на HTTP заявки (`RequestHandler`) използва логер (`Logger`). Един логер може да обслужва
много обработчици, но не е тяхна съставна част:

```mermaid
classDiagram
    RequestHandler "0..*" --> "1" Logger: logs through
```

`0..*` означава нула или повече, `1..*` — един или повече, а `1` — точно един. `*` означава много.
В тази връзка обработчикът е потребител на услугата, а логерът — доставчик. Стрелката показва, че обработчикът
знае за логера; логерът не пази връзка към обработчика. Примерът показва само логването, не реален HTTP сървър.

```cpp
#include <iostream>
#include <string>

class Logger {
public:
    void Info(const std::string &message) const
    {
        std::cout << "[INFO] " << message << '\n';
    }
};

class RequestHandler {
private:
    const Logger &logger;
public:
    RequestHandler(const Logger &sharedLogger) : logger(sharedLogger) {}

    void Handle(const std::string &path) const
    {
        logger.Info("Handling " + path);
    }
};

int main()
{
    Logger logger;
    RequestHandler healthHandler(logger);
    RequestHandler usersHandler(logger);
    healthHandler.Handle("/health");
    usersHandler.Handle("/users");
    return 0;
}
```

**Резултати:**

```text
[INFO] Handling /health
[INFO] Handling /users
```

Двата обработчика съхраняват псевдоними към един логер, но не го създават или унищожават. Логерът трябва да
съществува през цялото време, през което го използват. Връзката не е „цяло–част“, за разлика от агрегацията.

### 2.2. Агрегация (aggregation)

Агрегацията е специален вид асоциация със смисъл **„цяло–част“**. Няколко обекта се обединяват физически или
логически в по-сложен обект, който координира използването им. Частите съществуват независимо от цялото и
могат да се използват и от други обекти.

Например тестов пакет (`TestSuite`) групира тестови случаи (`TestCase`) и координира изпълнението им.
Тестовете са създадени извън пакета и могат да се изпълняват самостоятелно или да участват в други пакети.
В UML празният ромб е откъм цялото:

```mermaid
classDiagram
TestSuite "0..*" o-- "2" TestCase: groups
```

```cpp
#include <iostream>
#include <string>

bool IsValidPort(int port)
{
    return port >= 1 && port <= 65535;
}

bool AcceptsHttpPort() { return IsValidPort(8080); }
bool RejectsInvalidPort() { return !IsValidPort(70000); }

class TestCase {
private:
    std::string name;
    bool (*check)();
public:
    TestCase(const std::string &testName, bool (*testFunction)())
        : name(testName), check(testFunction) {}

    bool Run() const
    {
        bool passed = check();
        std::cout << name << ": " << (passed ? "PASS" : "FAIL") << '\n';
        return passed;
    }
};

class TestSuite {
private:
    const TestCase &first;
    const TestCase &second;
public:
    TestSuite(const TestCase &firstTest, const TestCase &secondTest)
        : first(firstTest), second(secondTest) {}

    bool Run() const
    {
        bool firstPassed = first.Run();
        bool secondPassed = second.Run();
        return firstPassed && secondPassed;
    }
};

int main()
{
    TestCase validPort("accepts 8080", AcceptsHttpPort);
    TestCase invalidPort("rejects 70000", RejectsInvalidPort);
    bool passed;
    {
        TestSuite suite(validPort, invalidPort);
        passed = suite.Run();
    }
    bool standalonePassed = validPort.Run(); // Тестът съществува и без пакета.
    return passed && standalonePassed ? 0 : 1;
}
```

**Резултати:**

```text
accepts 8080: PASS
rejects 70000: PASS
accepts 8080: PASS
```

Обектът `TestSuite` не притежава тестовете. Те трябва да съществуват през цялото време, през което той ги
използва; иначе псевдонимите ще сочат към вече унищожени обекти. `bool (*check)()` е указател към функция без
параметри, която връща резултата от проверката. Тя трябва да е валидна, не нулев указател.

Пакетът изпълнява и двата теста, дори ако първият е неуспешен. За краткост броят им е точно два; примерът
не реализира откриване на тестове, обработка на изключения или пълна тестова библиотека.

### 2.3. Композиция (composition)

Композицията е по-строга връзка **„цяло–част“**: цялото притежава своите части, а жизненият им цикъл е
обвързан с неговия. В разглеждания модел частите не съществуват самостоятелно извън цялото. Създаването и
унищожаването на цялото определя създаването и унищожаването на неговите части.

Например HTTP отговор (`HttpResponse`) притежава буфер за тялото си (`BodyBuffer`). Буферът натрупва данните
за конкретния отговор и се освобождава с него. В UML запълненият ромб е откъм цялото:

```mermaid
classDiagram
    HttpResponse "1" *-- "1" BodyBuffer: owns
```

```cpp
#include <iostream>
#include <string>

class BodyBuffer {
private:
    std::string data;
public:
    void Append(const std::string &chunk) { data += chunk; }
    const std::string &GetData() const { return data; }
};

class HttpResponse {
private:
    int statusCode;
    BodyBuffer body;
public:
    HttpResponse(int status) : statusCode(status) {}
    void AppendBody(const std::string &chunk) { body.Append(chunk); }

    void Show() const
    {
        std::cout << "Status: " << statusCode << '\n';
        std::cout << "Body: " << body.GetData() << '\n';
    }
};

int main()
{
    HttpResponse response(200);
    response.AppendBody("{\"ok\":");
    response.AppendBody("true}");
    response.Show();
    return 0;
}
```

**Резултати:**

```text
Status: 200
Body: {"ok":true}
```

`body` е член-обект, а не псевдоним към външен буфер. Той се създава при създаването на `response` и се
унищожава автоматично с него. Самият клас `BodyBuffer` може да има и други обекти; композицията описва
конкретния буфер, притежаван от отговора. `Show()` извежда данните за проверка — не сериализира HTTP протокола
и не изпраща по мрежа.

**Забележка:** В оригиналния материал към „Composition“ е повторена диаграмата за наследяване от следващата
точка. Тя показва генерализация, а не композиция; тук е заменена с коректен пример.

### 2.4. Генерализация (generalization)

Генерализацията извежда общите характеристики на различни видове обекти в по-общ тип. Връзката има смисъл **„е вид“**
(`kind-of`, `type-of`), а не „е част от“. В C++ тя се реализира чрез наследяване.

Например приложение извежда съобщения чрез общ интерфейс `OutputSink`. `ConsoleSink` ги записва на конзолата,
а `MemorySink` ги събира в паметта за проверка в тестове. И двата са видове изход за съобщения, но изпълняват
операцията по различен начин. Празният триъгълник сочи към базовия клас:

```mermaid
classDiagram
    OutputSink <|-- ConsoleSink
    OutputSink <|-- MemorySink
```

```cpp
#include <iostream>
#include <string>
#include <vector>

class OutputSink {
public:
    virtual ~OutputSink() = default;
    virtual void Write(const std::string &message) = 0;
};

class ConsoleSink : public OutputSink {
public:
    void Write(const std::string &message) override
    {
        std::cout << message << '\n';
    }
};

class MemorySink : public OutputSink {
private:
    std::vector<std::string> messages;
public:
    void Write(const std::string &message) override
    {
        messages.push_back(message);
    }

    const std::vector<std::string> &GetMessages() const { return messages; }
};

void ReportStartup(OutputSink &output)
{
    output.Write("Server started on port 8080");
}

int main()
{
    ConsoleSink console;
    MemorySink memory;
    ReportStartup(console);
    ReportStartup(memory);
    std::cout << "Captured: " << memory.GetMessages().at(0) << '\n';
    return 0;
}
```

**Резултати:**

```text
Server started on port 8080
Captured: Server started on port 8080
```

`ReportStartup()` не проверява конкретния тип и не се променя при добавяне на нов изход: използва общия
договор `Write()`. Чисто виртуалната функция прави `OutputSink` абстрактен клас, а `override` обозначава
реализациите в производните класове. Виртуалният деструктор позволява безопасно унищожаване чрез базов указател.

Отделянето на общия интерфейс е генерализация; създаването на конкретни реализации е **специализация**.
Генерализацията не е асоциация. Тук наследяването е полезно за взаимозаменяемо поведение, а не само за групиране
на класове с подобни имена.

### 2.5. Сравнение на релациите

| Релация       | Смисъл                       | Жизнен цикъл на обектите                   | UML обозначение                    |
|---------------|------------------------------|--------------------------------------------|------------------------------------|
| Асоциация     | „Използва / взаимодейства с“ | Не определя зависимост на жизнения цикъл   | Линия                              |
| Агрегация     | „Има части“                  | Частите съществуват независимо от цялото   | Празен ромб откъм цялото           |
| Композиция    | „Притежава части“            | Цялото управлява жизнения цикъл на частите | Запълнен ромб откъм цялото         |
| Генерализация | „Е вид“                      | Описва връзка между типове, не притежание  | Празен триъгълник към базовия клас |

Псевдонимът или указателят сам по себе си не определя вида на връзката. Важно е кой притежава обекта и как
се управлява неговият жизнен цикъл.

Шаблоните в C++ и шаблоните за ОО дизайн са различни понятия: първите параметризират код с типове или
стойности, а вторите описват повтарящи се решения на задачи при проектирането на взаимодействащи класове.

## Задачи за самостоятелна работа

### Задача: мини инструмент за автоматизирани HTTP проверки

Разработете конзолно приложение **API Check Runner**, което изпълнява пакет от проверки на HTTP статуси,
записва резултатите и изчислява статистика за времената за отговор. Подобен инструмент може да се използва
като малка проверка след разполагане на приложение.

**Време:** около 90 минути за студент, усвоил упражненията и преизползващ посочените готови класове.
Това е ориентир, не изискване за писане на цялата програма от нулата.

**Обхват:** C++17, един `.cpp` файл, до 8 проверки. Не реализирайте HTTP клиент, реално измерване на време,
четене на файлове, меню, нишки или динамично управление на памет. HTTP статусите и времената се подават като
тестови данни. При грешни аргументи използвайте стандартни изключения.

#### 1. Подготовка: преизползвайте готовия код

Вземете от решените примери `CSamples<T, Size>`, `ConfigEntry<Key, Value>`, `OutputSink`, `ConsoleSink` и
`MemorySink`. Не ги пренаписвайте от нулата.

- Добавете към `ConfigEntry` константни функции `const Key &GetKey() const` и `const Value &GetValue() const`.
  Използвайте `ConfigEntry<std::string, int>` за настройката `"http.expectedStatus" = 200`.
- Разширете `CSamples` с конструктор без параметри за празен масив, `void Add(const T &value)`,
  `void Clear()`, `int GetCount() const`, `T Min() const` и `double Average() const`.
- `Add()` да хвърля `std::overflow_error` при запълнен капацитет, без да променя записаните данни. `Clear()`
  да нулира броя на записаните елементи. `Min()`, `Max()` и `Average()` да хвърлят `std::logic_error` при празен масив.
- `Average()` да натрупва сумата като `double`, за да не губи дробната част при елементи от тип `int`.

#### 2. Проверки: общ интерфейс и виртуално наследяване

Реализирайте следните класове. Всички данни да са `private`; достъпът на производните класове да е чрез функции.

| Клас              | Данни и отговорности                                                                                                                                                                                                                                  |
|-------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `Check`           | Име на проверката. Конструктор `Check(const std::string &name)`, виртуален деструктор, `const std::string &GetName() const`, чисто виртуални `bool Run() const` и `double GetElapsedMs() const`.                                                      |
| `TimedCheck`      | Наследява **виртуално и публично** `Check`. Съхранява подаденото време, проверява, че е неотрицателно, и реализира `GetElapsedMs()`. Конструктор `TimedCheck(const std::string &name, double elapsedMs)`.                                             |
| `LoggedCheck`     | Наследява **виртуално и публично** `Check`. Съхранява псевдоним към външен `OutputSink`. Конструктор `LoggedCheck(const std::string &name, OutputSink &output)` и защитена функция `void LogResult(bool passed) const`.                               |
| `HttpStatusCheck` | Наследява публично `TimedCheck` и `LoggedCheck`. Съхранява очакван и действителен HTTP статус. Конструктор `HttpStatusCheck(const std::string &name, int expectedStatus, int actualStatus, double elapsedMs, OutputSink &output)`. Реализира `Run()`. |

`Run()` сравнява двата статуса, записва точно един ред `"<име>: PASS"` или `"<име>: FAIL"` чрез `LogResult()`
и връща резултата. И двата статуса трябва да са в диапазона 100–599; при невалиден статус или отрицателно
време конструкторът да хвърля `std::invalid_argument`. Подадените времена са крайни числа.

`HttpStatusCheck` трябва да инициализира общия виртуален базов клас `Check`, както и двата си преки базови
класа. Обектът трябва да съдържа **само едно име на проверката**. `TimedCheck` и `LoggedCheck` остават абстрактни.

#### 3. Брояч с предефинирани операции

Реализирайте клас `Counter` за броя успешно изпълнени проверки. Той има `private` целочислена стойност,
конструктор без параметри за нула, конструктор с неотрицателна начална стойност и `int GetValue() const`.

Предефинирайте:

- `Counter operator+(const Counter &other) const` — сумира два брояча, без да променя операндите;
- `Counter operator-(const Counter &other) const` — връща разликата; отрицателен резултат е грешка;
- `Counter &operator=(const Counter &other)` — поддържа самоприсвояване и верижно присвояване;
- `Counter &operator++()` — увеличава стойността и връща текущия обект;
- `Counter operator++(int)` — увеличава стойността, но връща копие на **старата** стойност;
- приятелска функция `std::ostream &operator<<(std::ostream &out, const Counter &counter)` — извежда
  стойността чрез пряк достъп до `private` данните.

Отрицателна начална стойност или отрицателна разлика да води до `std::invalid_argument`. За задачата всички
броячи и техните суми са малки и се побират в `int`; не е необходимо да реализирате защита от числово препълване.

#### 4. Пакет от проверки: агрегация, композиция и псевдоними

Реализирайте клас `CheckSuite`, който съдържа:

- масив от най-много 8 **непритежавани** указателя към `Check` и брой добавени проверки;
- собствен член-обект `CSamples<double, 8>` за времената на последното изпълнение;
- конструктор без параметри за празен пакет; деструкторът не трябва да унищожава външните проверки.

Класът има следните функции:

- `void Add(Check &check)` — добавя една проверка;
- `void Add(Check *const checks[], int count)` — предефинирана функция за добавяне на няколко проверки;
- `Check &At(int index)` и `const Check &At(int index) const` — връщат псевдоним към проверка; при невалиден
  индекс хвърлят `std::out_of_range`;
- `int GetCount() const` — връща броя добавени проверки;
- `Counter Run()` — изчиства старите времена, изпълнява всички проверки през базови указатели, записва
  времето на всяка и връща броя успешни проверки;
- `const CSamples<double, 8> &GetDurations() const` — връща константен псевдоним към собствените измервания.

При неуспешна проверка `Run()` трябва да продължи със следващата; `FAIL` не е изключение. При всяко ново
изпълнение броячът започва от нула. Празен пакет връща нулев брояч и оставя времената празни.

При запълнен пакет `Add()` да хвърля `std::overflow_error`. Груповото добавяне трябва да провери броя,
капацитета и всички указатели **преди** промяната: отрицателен брой, нулев масив при положителен брой или
нулев елемент са `std::invalid_argument`. Нулев брой не добавя нищо. При грешка пакетът остава непроменен.
Подателят гарантира, че масивът има поне `count` елемента.

Проверките и изходът за съобщения трябва да съществуват по-дълго от обектите, които ги използват. Една проверка
може да участва в повече от един пакет. При извикване през константен `CheckSuite` използвайте константната
версия на `At()`; не преобразувайте премахващо `const`.

#### 5. Демонстрационен сценарий и очакван резултат

Създайте три `HttpStatusCheck`, използвайки очаквания статус от конфигурационния запис:

| Име        | Очакван статус | Действителен статус | Време в ms |
|------------|----------------|---------------------|------------|
| `/health`  | 200            | 200                 | 12.5       |
| `/users`   | 200            | 503                 | 40.0       |
| `/version` | 200            | 200                 | 22.5       |

Използвайте един споделен `MemorySink`. Добавете `/health` чрез единичната версия на `Add()`, а другите две —
чрез груповата. Запазете независим псевдоним `Check &first = suite.At(0)` и покажете, че името му е `/health`.

След едно извикване на `Run()` изведете събраните съобщения и обобщението. Може да използвате `std::fixed`
и `std::setprecision(1)` за времената:

```text
/health: PASS
/users: FAIL
/version: PASS
Passed: 2/3
Latency ms: min=12.5, max=40.0, avg=25.0
```

Изпълнете същия пакет втори път. Резултатът отново трябва да е 2, времената да останат точно три, а
`MemorySink` да съдържа шест съобщения — той натрупва логове, докато пакетът заменя измерванията си.

Създайте втори пакет само с `/health`, без да копирате проверката. Неговият резултат е 1; сумата на броячите
от двата пакета е 3. Това е брой успешни **изпълнения**, не брой различни проверки.

Демонстрирайте също извикване през `const CheckSuite &`, верижно присвояване на броячи и повторение на една
от проверките с `ConsoleSink` чрез отделен `HttpStatusCheck` със същите тестови данни.
