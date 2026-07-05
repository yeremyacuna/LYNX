#pragma once
#include <iostream>
#include <string>

using namespace System;
using std::string; using std::cout; using std::cin; using std::getline; using std::endl; using std::to_string;

class Vehicle {
private:
    string plate;   // placa
    string brand;   // marca
    string model;
    string color;
    int    year;

public:
    // Vehicle: constructor vacio
    // deja los datos del vehiculo con valores por defecto
    Vehicle() {
        plate = "";
        brand = "";
        model = "";
        color = "";
        year = 0;
    }

    // Vehicle: constructor completo del vehiculo
    Vehicle(string _plate, string _brand, string _model, string _color, int _year) {
        plate = _plate;
        brand = _brand;
        model = _model;
        color = _color;
        year = _year;
    }

    // getters: devuelven cada dato del vehiculo
    string getPlate() { return plate; }
    string getBrand() { return brand; }
    string getModel() { return model; }
    string getColor() { return color; }
    int    getYear() { return year; }

    string getPlates() const { return plate; }
    int    getYears() const { return year; }

    // setters: actualizan los atributos del vehiculo
    void setColor(string _color) { color = _color; }
    void setPlate(string _plate) { plate = _plate; }
    void setBrand(string _brand) { brand = _brand; }
    void setModel(string _model) { model = _model; }
    void setYear(int _year) { year = _year; }
    

    // toString: compacta los datos en una sola cadena util para imprimir o guardar
    string toString() const {
        return plate + "|" + brand + " " + model + "|" + color + "|" + std::to_string(year);
    }

    // para MainMenu)
    void mostrar(int x, int y) {
        Console::SetCursorPosition(x, y); cout << "Placa  : " << plate << endl;
        Console::SetCursorPosition(x, y+2); cout << "Marca  : " << brand << endl;
        Console::SetCursorPosition(x, y+4); cout << "Modelo : " << model << endl;
        Console::SetCursorPosition(x, y+6); cout << "Color  : " << color << endl;
        Console::SetCursorPosition(x, y+8); cout << "Anio   : " << year << endl;
    }

    string getCodigo() { return plate; }
};
