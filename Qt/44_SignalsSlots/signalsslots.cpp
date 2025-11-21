#include <vsn_object.h>
#include <last.h>

using namespace VSN;
// In Vision, we have an alternative to the callback technique: 
// We use signals and slots.A signal is emitted when a particular 
// event occurs. Vision's objects have many predefined signals, 
// but we can always subclass objects to add our own signals to them. 
// A slot is a function that is called in response to a particular signal. 
// Vision's objects have many pre - defined slots, but it is common 
// practice to subclass widgets and add your own slots so that you 
// can handle the signals that you are interested in.

/* Shape */
class Shape : public Object
{
    VSN_OBJECT(Shape)
public:
    Shape() : m_data({ 11, 110, "None"}) {}
public:
    struct Data 
    {
        int color;
        int width;
        std::string name;
    };
    // legacy macro syntax
    VSN_SIGNAL(Public, DataChanged, void DataChanged(const Shape::Data& data), data)
    // legacy macro syntax
    VSN_SLOT  (Public, SetData, void SetData(const Shape::Data& data))
private:
    Data m_data;
};

// ---
void Shape::SetData(const Data& data)
{
    if (m_data.name != data.name)
    {
        m_data = data;
        emit DataChanged(data); // triggers the signal
    }
}

/* Counter */
class Counter : public Object
{
    VSN_OBJECT(Counter)
public:
    Counter() 
    { 
        m_value = 0;
        m_strName = "None";
    }
public:
    int GetValue() const { return m_value; }
    std::string GetName() const { return m_strName; }

    VSN_SIGNAL(Public, ValueChanged, void ValueChanged(int newValue),  newValue) // only required when using the VSLOT() macro
    VSN_SIGNAL(Public, NameChanged,  void NameChanged(std::string newName), newName)

    void SetValue(int value); // only required to declare the slot for the method pointer
    void SetName(std::string value); // only required to declare the slot for the method pointer
private:
    int m_value;
    std::string m_strName;
};

void Counter::SetValue(int value)
{
    if (value != m_value) 
    {
        m_value = value;
        emit ValueChanged(value); // triggers the signal
    }
}

void Counter::SetName(std::string name)
{
    if (name != m_strName)
    {
        m_strName = name;
        emit NameChanged(name); // triggers the signal
    }
}


/* int main() */
int main()
{
    // 0 older syntax shown for backward compatibility, not recommended
    Shape objA, objB;
    bool done = Object::Connect(&objA, VSIGNAL(DataChanged(const Shape::Data&)), &objB, VSLOT(SetData(const Shape::Data&)));
    VSN_ASSERT(done);
    objA.SetData(Shape::Data{10, 1000, "Hello World!"});
    done = Object::Disconnect(&objA, VSIGNAL(DataChanged(const Shape::Data&)), &objB, VSLOT(SetData(const Shape::Data&)));
    VSN_ASSERT(done);

    // 1 method pointer
    Counter counterA1;
    Counter counterB1;
    done = Object::Connect(&counterA1, &Counter::ValueChanged, &counterB1, &Counter::SetValue);
    VSN_ASSERT(done);
    counterA1.SetValue(110);
    done = Object::Disconnect(&counterA1, &Counter::ValueChanged, &counterB1, &Counter::SetValue);
    VSN_ASSERT(done);

    // 2 lambda expression (You can also connect to functors or C++11 lambdas:)
    Counter counterA2;
    Counter counterB2;
    done = Counter::Connect(&counterA2, &Counter::ValueChanged, &counterB2, [&counterB2](int newValue)
        {
            counterB2.SetValue(newValue);
        });
    VSN_ASSERT(done);
    counterA2.SetValue(11);
    done = Object::Disconnect(&counterA2, &Counter::ValueChanged, &counterB2);
    VSN_ASSERT(done);

    // 3 lambda expression (You can also connect to functors or C++11 lambdas:)
    Counter counterA3;
    Counter counterB3;
    done = Counter::Connect(&counterA3, &Counter::NameChanged, &counterB3, [&counterB3](std::string newValue)
        {
            counterB3.SetName(newValue);
        });
    VSN_ASSERT(done);
    counterA3.SetName("Hello World!");
    done = Object::Disconnect(&counterA3, &Counter::NameChanged, &counterB3);
    VSN_ASSERT(done);

    return 0;
}
