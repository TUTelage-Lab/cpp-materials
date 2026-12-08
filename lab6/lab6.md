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

### Изпитна задача: API Check Runner

Разработете конзолно приложение за изпълнение на пакет от проверки на HTTP статуси, записване на резултатите
и изчисляване на статистика за времената за отговор.

#### 1. Задължителни класове

Всички член-променливи са `private`. Методите са `public`, освен изрично посочените като `protected`.

##### `ConfigEntry<Key, Value>` — конфигурационен запис

- Полета: `Key key`, `Value value`.
- Конструктор: `ConfigEntry(const Key &key, const Value &value)`.
- Методи: `const Key &getKey() const`, `const Value &getValue() const`, `void show() const`.

##### `CSamples<T, Size>` — измервания с фиксиран капацитет

- Полета: `T values[Size]`, `int count`. `Size` е положителен целочислен шаблонен параметър.
- Конструктори: `CSamples()`, `CSamples(const T values[], int count)`.
- Методи: `void add(const T &value)`, `void clear()`, `int getCount() const`, `T min() const`,
  `T max() const`, `double average() const`.
- Празният обект съдържа нула измервания. Конструкторът с масив копира най-много `Size` елемента.
  `clear()` премахва записаните измервания. `average()` връща дробен резултат и за целочислени данни.

##### `OutputSink` — абстрактен изход за съобщения

- Няма член-променливи.
- Виртуален деструктор и чисто виртуален метод `void write(const std::string &message)`.

##### `ConsoleSink` — конзолен изход

- Наследява публично `OutputSink`. Няма собствени член-променливи.
- Метод: `void write(const std::string &message)` — извежда съобщението на отделен ред.

##### `MemorySink` — изход в паметта

- Наследява публично `OutputSink`.
- Поле: `std::vector<std::string> messages`.
- Методи: `void write(const std::string &message)`, `const std::vector<std::string> &getMessages() const`.
- Съобщенията се съхраняват в реда на записването им.

##### `Check` — абстрактна проверка

- Поле: `std::string name`.
- Конструктор: `Check(const std::string &name)`; виртуален деструктор.
- Метод: `const std::string &getName() const`.
- Чисто виртуални методи: `bool run() const`, `double getElapsedMs() const`.

##### `TimeCheck` — абстрактна проверка с време за изпълнение

- Наследява виртуално и публично `Check`.
- Поле: `double elapsedMs`.
- Конструктор: `TimeCheck(const std::string &name, double elapsedMs)`.
- Метод: `double getElapsedMs() const`.

##### `LoggedCheck` — абстрактна проверка с изход за резултата

- Наследява виртуално и публично `Check`.
- Поле: `OutputSink &output`.
- Конструктор: `LoggedCheck(const std::string &name, OutputSink &output)`.
- Защитен метод: `void logResult(bool passed) const`.

##### `HttpStatusCheck` — проверка на HTTP статус

- Наследява публично `TimeCheck` и `LoggedCheck`.
- Полета: `int expectedStatus`, `int actualStatus`.
- Конструктор: `HttpStatusCheck(const std::string &name, int expectedStatus, int actualStatus,
  double elapsedMs, OutputSink &output)`.
- Метод: `bool run() const` — резултатът е успешен при равенство на статусите. Всяко изпълнение записва
  едно съобщение във формат `"<име>: PASS"` или `"<име>: FAIL"`.
- Обектът съдържа един общ базов подобект `Check`.

##### `Counter` — брояч на успешните изпълнения

- Поле: `int value`.
- Конструктори: `Counter()` с начална стойност нула, `Counter(int value)`, копиращ конструктор.
- Метод: `int getValue() const`.
- Оператори: `Counter operator+(const Counter &other) const`, `Counter operator-(const Counter &other) const`,
  `Counter &operator=(const Counter &other)`, `Counter &operator++()`, `Counter operator++(int)`.
- Приятелска функция: `std::ostream &operator<<(std::ostream &out, const Counter &counter)`.
- Сумата и разликата не променят операндите. Префиксният `++` връща текущия обект, а постфиксният — старата
  стойност. Присвояването поддържа самоприсвояване и верижно присвояване. Стойностите се побират в `int`.

##### `CheckSuite` — пакет от проверки

- Полета: `Check *checks[8]`, `int count`, `CSamples<double, 8> durations`.
- Конструктор без параметри за празен пакет.
- Предефинирани методи: `void add(Check &check)`, `void add(Check *const checks[], int count)`.
- Методи за достъп: `Check &at(int index)`, `const Check &at(int index) const`, `int getCount() const`,
  `const CSamples<double, 8> &getDurations() const`.
- Метод: `Counter run()` — изпълнява всички проверки полиморфно и връща броя успешни изпълнения.
- Пакетът не притежава проверките. Една проверка може да участва в няколко пакета. Измерванията принадлежат
  на пакета и описват само последното му изпълнение. Празен пакет дава нула успехи и нула измервания.
- Неуспешният резултат на проверка не прекратява изпълнението на останалите.

#### 2. Валидация и обработка на грешки

- HTTP статусите са в диапазона 100–599, времената са крайни неотрицателни числа, а броячите са неотрицателни.
  Нарушаването на тези ограничения, включително отрицателна разлика на броячи, води до `std::invalid_argument`.
- Невалидни входни масиви, отрицателен брой елементи и нулеви указатели към добавяни проверки водят до
  `std::invalid_argument`. При нулев брой елементи се допуска нулев указател към масива.
- Добавяне над капацитета води до `std::overflow_error`, без частична промяна на съдържанието.
- Невалиден индекс води до `std::out_of_range`.
- Статистика върху празни измервания води до `std::logic_error`.

#### 3. Демонстрация в `main()`

Използвайте конфигурационен запис `"http.expectedStatus" = 200` и следните данни:

| Име        | Очакван статус | Действителен статус | Време в ms |
|------------|----------------|---------------------|------------|
| `/health`  | 200            | 200                 | 12.5       |
| `/users`   | 200            | 503                 | 40.0       |
| `/version` | 200            | 200                 | 22.5       |

Демонстрацията трябва да показва чрез конзолен изход, без асърти:

- работа с единично и групово добавяне, псевдоним към проверка и достъп през константен пакет;
- резултатите от трите проверки, 2 успеха от 3 и статистика: минимум 12.5 ms, максимум 40.0 ms, средно 25.0 ms;
- повторно изпълнение с 2 успеха, 3 измервания и общо 6 съобщения в споделения `MemorySink`;
- втори пакет с `/health`, даващ 1 успех, и сума 3 на успешните изпълнения от двата пакета;
- работа с `ConsoleSink`, префиксно и постфиксно увеличаване, сума, разлика и верижно присвояване на броячи;
- дробна средна стойност 100.5 за целочислените измервания 120 и 81;
- обработка на грешка при запълнен капацитет, празни измервания и невалиден индекс.

#### 4. Резултат за предаване

Предайте компилируем изходен код и UML диаграма, показваща наследяването и релациите асоциация, агрегация,
композиция и генерализация. Решението трябва да демонстрира класове и обекти, конструктори и деструктори,
предефинирани и приятелски функции, псевдоними, наследяване, полиморфизъм, предефинирани операции и шаблони.
