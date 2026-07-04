#pragma once
#include "../include/Queue.h"
#include "../include/DoublyLinkedList.h"
#include "../include/Stack.h"
#include "../include/GraphAdjacencyList.h"
#include "../include/AdvancedSorts.h"
#include "../include/SearchAlgorithms.h"
#include "../include/AVLTree.h"
#include "Trip.h"
#include "AuthManager.h"
#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

//  TripManager
//  Maneja el ciclo de vida de un viaje usando las 4 estructuras:
//  waitingQueue -> Queue<Trip>             viajes esperando conductor (FIFO)
//  activeTrips  -> DoublyLinkedList<Trip>  viajes en curso ahora mismo
//  history      -> Stack<Trip>             historial (el ultimo viaje queda top)

class TripManager {
private:
    Queue<Trip> waitingQueue;
    DoublyLinkedList<Trip> activeTrips;
    Stack<Trip> history;
    int tripCounter;

    Graph<string> cityGraph;
    vector<string> cityNames;
    
    unordered_map<string, string> cityIdByDisplayName;
    unordered_set<string> usedTripIds;
    bool graphLoaded;

    static bool tripIdLess(const Trip& a, const Trip& b)
    {
        return a.getTripId() < b.getTripId();
    }

    /* desempate por tripId.Sino dos viajes con el
    MISMO precio se pisarian al insertarlos en el AVLTree */
    static bool tripPriceLess(const Trip& a, const Trip& b)
    {
        if (a.getPrice() != b.getPrice())
            return a.getPrice() < b.getPrice();
        return a.getTripId() < b.getTripId();
    }

    static bool tripPriceGreater(const Trip& a, const Trip& b)
    {
        return a.getPrice() > b.getPrice();
    }

    // extre los id de cada trip
    static int extractTripNumber(const string& tripId) {
        if (tripId.size() < 5) return 0;
        if (tripId.substr(0, 4) != "TRP-") return 0;
        try {
            return std::stoi(tripId.substr(4));
        }
        catch (...) {
            return 0;
        }
    }

    // Genera ID unico: TRP-00001, TRP-00002
    string generateId() {
        tripCounter++;

        std::ostringstream line;
        line << "TRP-" << std::setw(5) << std::setfill('0') << tripCounter;

        return line.str();
    }

    

    // Copia el Stack a un arreglo sin destruirlo (para poder recorrerlo)
    Trip* historyToArray(int& n) {
        n = history.getSize();
        if (n == 0) return nullptr;
        Trip* arr = new Trip[n];
        Stack<Trip> temp;

        for (int i = 0; i < n; i++) {
            arr[i] = history.peek();
            temp.push(history.peek());
            history.pop();
        }

        while (!temp.isEmpty()) {
            history.push(temp.peek());
            temp.pop();
        }

        return arr;
    }

public:
    TripManager(): tripCounter(0), cityGraph(7000, false), graphLoaded(false) {
        

    }

    // Acceso a las estructuras (las usa AdministratorMenu)
    Queue<Trip>& getWaitingQueue() { return waitingQueue; }
    DoublyLinkedList<Trip>& getActiveTrips() { return activeTrips; }
    Stack<Trip>& getHistory() { return history; }
    int getTotalWaiting() { return waitingQueue.getSize(); }
    int getTotalActiveTrips() { return activeTrips.getSize(); }
    int getTotalHistoryTrips() { return history.getSize(); }

    // previewNextTripId: muestra cual seria el proximo id sin consumirlo todavia
    string previewNextTripId() const {
        std::ostringstream out;
        out << "TRP-"
            << std::setw(5)
            << std::setfill('0')
            << (tripCounter + 1);

        return out.str();
    }

    // reconstruir contador de viajes o ids para el file trip
    void rebuildTripCounter() {
        int maxId = 0;

        waitingQueue.forEach([&](Trip t) {
            int actual = extractTripNumber(t.getTripId());
            if (actual > maxId) maxId = actual;
            });

        for (int i = 0; i < activeTrips.getSize(); i++) {
            int actual = extractTripNumber(activeTrips.get(i).getTripId());
            if (actual > maxId) maxId = actual;
        }

        int n = 0;
        Trip* historial = historyToArray(n);
        for (int i = 0; i < n; i++) {
            int actual = extractTripNumber(historial[i].getTripId());
            if (actual > maxId) maxId = actual;
        }
        delete[] historial;

        if (maxId >= 10000) tripCounter = maxId - 10000;
        else tripCounter = 0;
    }

    // createTrip: crea el viaje, calcula precio y lo encola como pendiente
    // si no hay conductor, guarda "Por asignar" y deja driverDni vacio
    Trip createTrip(string origin, string destination, int tipo, float km,
        string driverName, string driverDni, string passengerDni, string date) {
        Trip t(generateUniqueTripId(), origin, destination, 0.0f, driverName, driverDni, passengerDni, date);
        t.setTipe(tipo);
        t.setPrice(t.calcPrice(tipo, km));
        t.setStatus("pendiente");
        if (driverName.empty()) {
            t.setDriverName("Por asignar");
            t.setDriverDni("");
        }
        waitingQueue.enqueue(t);
        cout << "   [EXITOSO] Viaje " << t.getTripId() << " creado | S/ " << t.getPrice() << "\n";
        return t;
    }

    Trip createTrip2(string origin, string destination, int tipo, float km,
        string driverName, string driverDni, string passengerDni, string date) {
        Trip t(generateUniqueTripId(), origin, destination, 0.0f, driverName, driverDni, passengerDni, date);
        t.setTipe(tipo);
        t.setPrice(t.calcPrice(tipo, km));
        t.setStatus("completado");
        if (driverName.empty()) {
            t.setDriverName("Por asignar");
            t.setDriverDni("");
        }
        waitingQueue.enqueue(t);
        cout << "   [EXITOSO] Viaje " << t.getTripId() << " creado | S/ " << t.getPrice() << "\n";
        return t;
    }

    // assignDriver: toma el primer viaje pendiente y lo pasa a activos
    // tambien marca al conductor como ocupado dentro del AuthManager
    bool assignDriver(string driverDni, AuthManager& auth) {
        if (waitingQueue.isEmpty()) { cout << "  [!] No hay viajes en espera.\n"; return false; }
        Driver d = auth.getDriverByDni(driverDni);
        if (d.getDni() == "" || !d.getIsAvailable()) {
            cout << "   [!] Conductor invalido o no disponible.\n";
            return false;
        }

        Trip t = waitingQueue.getFront();
        waitingQueue.dequeue();
        t.setDriverName(d.getName());
        t.setDriverDni(d.getDni());
        t.setStatus("en_curso");
        activeTrips.pushBack(t);
        auth.driverAcceptRide(driverDni, t.getPrice());
        cout << "   [EXITOSO] Viaje " << t.getTripId() << " asignado.\n";
        return true;
    }

    // Cancela el primer viaje en la cola y lo manda al historial
    void cancelTrip() {
        if (waitingQueue.isEmpty()) { cout << "  [!] Cola vacia.\n"; return; }
        Trip t = waitingQueue.getFront();
        waitingQueue.dequeue();
        t.setStatus("cancelado");
        history.push(t);
        cout << "   [ERROR] Viaje " << t.getTripId() << " cancelado.\n";
    }

    // finishTrip: mueve un viaje activo al historial como completado
    // actualiza al pasajero y libera al conductor si el viaje ya tenia driverDni
    bool finishTrip(string tripId, AuthManager& auth) {
        for (int i = 0; i < activeTrips.getSize(); i++) {
            if (activeTrips.get(i).getTripId() == tripId) {
                Trip t = activeTrips.get(i);
                t.setStatus("completado");
                auth.addTripToUser(t.getPassengerDni(), t.getPrice());
                if (!t.getDriverDni().empty()) {
                    auth.driverFinishRide(t.getDriverDni());
                }
                history.push(t);
                activeTrips.remove(i);
                cout << "   [EXITOSO] Viaje " << tripId << " completado.\n";
                return true;
            }
        }
        cout << "   [!] Viaje no encontrado en activos.\n";
        return false;
    }

    // Devuelve el primer viaje en cola sin sacarlo
    Trip getNextInQueue() {
        if (waitingQueue.isEmpty()) return Trip();
        return waitingQueue.getFront();
    }

    // Busca el conductor disponible con mejor rating
    // Devuelve su DNI, o "" si no hay ninguno
    string matchBestDriver(AuthManager& auth) {
        string bestDni = "";
        float bestRating = -1.0f;
        LinkedList<Driver>* dl = auth.getDriverList();

        for (int i = 0; i < dl->getSize(); i++) {
            Driver d = dl->get(i);
            if (d.getIsAvailable() && d.getRating() > bestRating) {
                bestRating = d.getRating();
                bestDni = d.getDni();
            }
        }
        return bestDni;
    }

    // FUNCIONES DE VER COMPLETADO
    void viewWaiting() {
        cout << "\nCOLA DE ESPERA (" << waitingQueue.getSize() << " viajes)\n";
        if (waitingQueue.isEmpty()) {
            cout << "  Sin viajes pendientes.\n";
            return;
        }
        waitingQueue.print();
    }

    void viewActive() {
        cout << "VIAJES ACTIVOS (" << activeTrips.getSize() << ")\n";
        if (activeTrips.isEmpty()) {
            cout << "  Sin viajes activos.\n";
            return;
        }

        for (int i = 0; i < activeTrips.getSize(); i++) {
            cout << "  [" << i + 1 << "] " << activeTrips.get(i).toString() << "\n";
        }
    }

    void viewHistory() {
        cout << "HISTORIAL DE VIAJES (" << history.getSize() << ")\n";
        int n = 0;
        Trip* arr = historyToArray(n);

        if (!arr) {
            cout << "  Sin historial registrado.\n";
            return;
        }

        for (int i = 0; i < n; i++) {
            cout << "  [" << i + 1 << "] " << arr[i].toString() << "\n";
        }

        delete[] arr;
    }

    bool tripIdExists(string id)
    {
        bool exists = false;

        waitingQueue.forEach([&](Trip t) {
            if (t.getTripId() == id)
                exists = true;
            });

        for (int i = 0; i < activeTrips.getSize(); i++) {
            if (activeTrips.get(i).getTripId() == id)
                exists = true;
        }

        int n = 0;
        Trip* historial = historyToArray(n);

        for (int i = 0; i < n; i++) {
            if (historial[i].getTripId() == id)
                exists = true;
        }

        delete[] historial;
        return exists;
    }

    string generateUniqueTripId()
    {
        string id;

        do
        {
            id = generateId();
        } while (usedTripIds.find(id) != usedTripIds.end());

        usedTripIds.insert(id);
        return id;
    }

    void sanitizeTripIds()
    {
        vector<Trip> trips = exportAllTrips();
        vector<string> usedIds;

        rebuildTripCounter();
        syncUsedTripIds();

        for (int i = 0; i < (int)trips.size(); i++)
        {
            string currentId = trips[i].getTripId();
            bool duplicated = false;

            for (int j = 0; j < (int)usedIds.size(); j++)
            {
                if (usedIds[j] == currentId)
                {
                    duplicated = true;
                    break;
                }
            }

            if (currentId == "" || duplicated)
            {
                string newId;

                do
                {
                    newId = generateId();
                } while (std::find(usedIds.begin(), usedIds.end(), newId) != usedIds.end());

                trips[i].setTripId(newId);
                usedIds.push_back(newId);
            }
            else
            {
                usedIds.push_back(currentId);
            }
        }


        waitingQueue.clear();
        activeTrips.clear();
        history.clear();

        for (int i = 0; i < (int)trips.size(); i++)
        {
            string status = trips[i].getStatus();

            if (status == "pendiente")
            {
                waitingQueue.enqueue(trips[i]);
            }
            else if (status == "en_curso")
            {
                activeTrips.pushBack(trips[i]);
            }
            else
            {
                history.push(trips[i]);
            }
        }

        rebuildTripCounter();
    }

    void syncUsedTripIds()
    {
        usedTripIds.clear();

        vector<Trip> trips = exportAllTrips();

        for (int i = 0; i < (int)trips.size(); i++)
        {
            if (trips[i].getTripId() != "")
            {
                usedTripIds.insert(trips[i].getTripId());
            }
        }
    }

    //  LAMBDAS

    // LAMBDA 1: muestra el estado de la cola en una linea
    void mostrarEstadoCola() {
        auto etiqueta = [](int pendientes) -> string {
            if (pendientes == 0) return "[--] Sin viajes en espera";
            return "[>>] " + to_string(pendientes) + " viaje(s) esperando conductor";
            };
        cout << "  Cola: " << etiqueta(waitingQueue.getSize());
    }

    // LAMBDA 2: suma precios de viajes en cola con sumBy() de Queue
    float calcTotalEnCola() {
        return waitingQueue.sumBy([](Trip t) { return t.getPrice(); });
    }

    // LAMBDA 3: cuenta viajes activos con countIf() de DoublyLinkedList
    int contarViajesEnCurso() {
        return activeTrips.countIf([](Trip t) { return t.getStatus() == "en_curso"; });
    }

    // Cuenta cuántos viajes del historial están completados
    int contarViajesCompletados() {
        int n = 0;
        Trip* arr = historyToArray(n);

        if (!arr)
            return 0;

        int count = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i].getStatus() == "completado")
                count++;
        }

        delete[] arr;
        return count;
    }

    // Cuenta cuántos viajes del historial están cancelados
    int contarViajesCancelados() {
        int n = 0;
        Trip* arr = historyToArray(n);

        if (!arr)
            return 0;

        int count = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i].getStatus() == "cancelado")
                count++;
        }

        delete[] arr;
        return count;
    }

    // LAMBDA 4: muestra la cola de espera con posicion con Queue::forEach
    // Se usa en listarViajes() del AdministratorMenu para mostrar la cola sin sacar elementos
    void viewWaitingDetailed() {
        cout << "COLA DE ESPERA (" << waitingQueue.getSize() << " viajes)\n";
        if (waitingQueue.isEmpty()) {
            cout << "  Sin viajes pendientes.\n";
            return;
        }

        int posicion = 1;
        waitingQueue.forEach([&](Trip t) {
            cout << "  [" << posicion++ << "] " << t.toString() << "\n";
            });
    }

    // LAMBDA 5: busca el ultimo viaje de un pasajero en el historial con Stack::findInStack
   // No destruye la pila. Se usa en buscarUsuario() del AdministratorMenu
    Trip getLastTripByPassenger(string dni) {
        return history.findInStack([&](Trip t) { return t.getPassengerDni() == dni; });
    }

    // cancelActiveTrip: cancela un viaje activo, lo manda al historial
    // y devuelve el conductor a disponible si estaba asignado
    bool cancelActiveTrip(string tripId, AuthManager& auth) {
        for (int i = 0; i < activeTrips.getSize(); i++) {
            if (activeTrips.get(i).getTripId() == tripId) {
                Trip t = activeTrips.get(i);
                t.setStatus("cancelado");
                if (!t.getDriverDni().empty()) {
                    auth.driverFinishRide(t.getDriverDni());
                }
                history.push(t);
                activeTrips.remove(i);
                return true;
            }
        }
        return false;
    }

    /*  RECURSIVIDAD
    Suma la ganancia de la plataforma (20% de cada viaje completado).
    si el viaje esta completado -> suma 20% de su precio
    si no                       -> solo sigue*/
private:
    float sumarGananciaRec(Trip* arr, int indice, int total) {
        if (indice == total) return 0.0f;
        float resto = sumarGananciaRec(arr, indice + 1, total);
        if (arr[indice].estaCompletado())
            return arr[indice].getPrice() * 0.20f + resto;
        return resto;
    }

public:
    float getTotalPlatformEarnings() {
        int n = 0;
        Trip* arr = historyToArray(n);
        if (!arr) return 0.0f;
        float total = sumarGananciaRec(arr, 0, n);
        delete[] arr;
        return total;
    }

    // Suma el precio total de TODOS los viajes completados (sin comisión, monto bruto)
    float getTotalIngresosCompletados() {
        int n = 0;
        Trip* arr = historyToArray(n);
        if (!arr) return 0.0f;

        float total = 0.0f;
        for (int i = 0; i < n; i++) {
            if (arr[i].getStatus() == "completado") {
                total += arr[i].getPrice();
            }
        }
        delete[] arr;
        return total;
    }



    // ordena viajes activos por precio de mayor a menor
    void sortActiveTripsByPrice() {
        int n = activeTrips.getSize();
        if (n <= 1) return;

        // Copiamos a arreglo auxiliar
        Trip* arr = new Trip[n];
        for (int i = 0; i < n; i++) arr[i] = activeTrips.get(i);

        // Selection Sort: busca el máximo en el subarreglo restante y lo pone al frente
        for (int i = 0; i < n - 1; i++) {
            int maxIdx = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j].getPrice() > arr[maxIdx].getPrice()) {
                    maxIdx = j;
                }
            }
            // Intercambiamos
            if (maxIdx != i) {
                Trip temp = arr[i];
                arr[i] = arr[maxIdx];
                arr[maxIdx] = temp;
            }
        }

        // Reconstruimos la lista doble
        activeTrips.clear();
        for (int i = 0; i < n; i++) activeTrips.pushBack(arr[i]);
        delete[] arr;
    }




    vector<Trip> getAllTripsSortedByPrice()
    {
        vector<Trip> trips = exportAllTrips();
        int n = (int)trips.size();

        if (n <= 1)
            return trips;

        Trip* arr = trips.data();

        AdvancedSorts<Trip>::heapSort(arr, n, tripPriceGreater);

        return trips;
    }

    vector<Trip> getAllTripsSortedById()
    {
        vector<Trip> trips = exportAllTrips();
        int n = (int)trips.size();

        if (n <= 1) return trips;

        Trip* arr = trips.data();

        AdvancedSorts<Trip>::heapSort(arr, n, tripIdLess);

        return trips;
    }

    Trip searchTripByIdBinary(string code)
    {
        vector<Trip> trips = getAllTripsSortedById();
        int n = (int)trips.size();

        if (n == 0) return Trip();

        Trip objetivo;
        objetivo.setTripId(code);

        int pos = SearchAlgorithms<Trip>::binarySearchRecursive(
            trips.data(),
            n,
            objetivo,
            tripIdLess
        );

        if (pos == -1) return Trip();

        return trips[pos];
    }

    /* AVLTree con TODOS los viajes (en espera + activos + historial),
    indexados por precio, y devuelve solo los que caen dentro de
    [precioMin, precioMax] (ambos incluidos)*/
    vector<Trip> buscarViajesPorRangoPrecio(float precioMin, float precioMax)
    {
        vector<Trip> todos = exportAllTrips();

        AVLTree<Trip> arbol(tripPriceLess);
        for (int i = 0; i < (int)todos.size(); i++)
            arbol.insertar(todos[i]);

        Trip minimo; minimo.setPrice(precioMin); minimo.setTripId("");
        Trip maximo; maximo.setPrice(precioMax); maximo.setTripId("~"); // '~' > cualquier ID real, asegura inclusividad

        return arbol.buscarEnRango(minimo, maximo);
    }

    // exportar todos los viajes
    vector<Trip> exportAllTrips()
    {
        vector<Trip> trips;

        waitingQueue.forEach([&](Trip t) {
            trips.push_back(t);
            });

        for (int i = 0; i < activeTrips.getSize(); i++) {
            trips.push_back(activeTrips.get(i));
        }

        int n = 0;
        Trip* historial = historyToArray(n);

        for (int i = 0; i < n; i++) {
            trips.push_back(historial[i]);
        }

        delete[] historial;

        return trips;
    }

    // cargar datos y construit graph
    void loadCityGraph(FileManager& file)
    {
        if (graphLoaded)
            return;

        cityGraph.clear();
        cityNames.clear();
        cityIdByDisplayName.clear();
   
        vector<FileManager::City> ciudades = file.leerCitiesCSV();
        vector<FileManager::Connection> conexiones = file.leerConnectionsCSV();
        
        // Hash para encontrar una ciudad en tiempo O(1)
        unordered_map<string, int> cityIndexById;
        cityIndexById.reserve(ciudades.size() * 2); // reservar

        for (int i = 0; i < (int)ciudades.size(); i++)
        {
            string displayName = ciudades[i].name;
            int graphIndex = cityGraph.addVertex(ciudades[i].id);

            if (graphIndex != -1)
            {
                cityNames.push_back(displayName);
                cityIdByDisplayName[displayName] = ciudades[i].id;
                cityIndexById[ciudades[i].id] = graphIndex;
            }
        }


        for (int i = 0; i < (int)conexiones.size(); i++)
        {
            auto itFrom = cityIndexById.find(conexiones[i].idfrom);
            auto itTo = cityIndexById.find(conexiones[i].idto);

            if (itFrom != cityIndexById.end() &&  itTo != cityIndexById.end())
            {
                int weightInHundredMeters = (int)(conexiones[i].weight * 100.0 + 0.5);
                cityGraph.addEdge(itFrom->second, itTo->second, weightInHundredMeters);
            }
        }
        
        graphLoaded = true;

        cout << "[OK] Grafo cargado correctamente.";
        cout << " Ciudades: "
            << cityGraph.getSize()
            << "\n";
    }

    // validar si existe ciudad
    bool cityExists(string city)
    {
        return cityIdByDisplayName.find(city) != cityIdByDisplayName.end();
    }

    // calcular distance
    double calculateDistance(string origen, string destino)
    {
        if (!graphLoaded)
            return -1;

        auto originIt = cityIdByDisplayName.find(origen);
        auto destinationIt = cityIdByDisplayName.find(destino);

        if (originIt == cityIdByDisplayName.end() || destinationIt == cityIdByDisplayName.end())
            return -1;

        int from = cityGraph.findVertex(originIt->second);
        int to = cityGraph.findVertex(destinationIt->second);

        if (from == -1 || to == -1)
            return -1;

        int distance = cityGraph.dijkstraDistance(from, to);

        if (distance == -1)
            return -1;

        return distance / 100.0;
    }

    void printCityGraph()
    {
        cityGraph.print();

    }
   
    // getters 
    Graph<string>& getCityGraph()
    {
        return cityGraph;
    }

    int getCityIndex(string city)
    {
        auto cityIt = cityIdByDisplayName.find(city);

        if (cityIt == cityIdByDisplayName.end())
            return -1;

        return cityGraph.findVertex(cityIt->second);
    }

    vector<string> getCityNames()
    {
        return cityNames;
    }

    struct RouteResult
    {
        bool originExists;
        bool destinationExists;
        bool connected;
        double kilometers;

        RouteResult()
        {
            originExists = false;
            destinationExists = false;
            connected = false;
            kilometers = -1.0;
        }
    };

    RouteResult validateRoute(string origen, string destino)
    {
        RouteResult result;

        auto originIt = cityIdByDisplayName.find(origen);
        auto destinationIt = cityIdByDisplayName.find(destino);

        result.originExists = originIt != cityIdByDisplayName.end();
        result.destinationExists = destinationIt != cityIdByDisplayName.end();

        if (!result.originExists || !result.destinationExists)
            return result;

        int from = cityGraph.findVertex(originIt->second);
        int to = cityGraph.findVertex(destinationIt->second);

        if (from == -1 || to == -1)
            return result;

        int distance = cityGraph.dijkstraDistance(from, to);

        if (distance == -1)
            return result;

        result.connected = true;
        result.kilometers = distance / 100.0;

        return result;
    }
};
