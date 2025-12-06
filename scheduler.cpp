#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

struct Proceso {
    string id;
    int ti;
    int t;
    int tf;
    int T;
    int E;
    double I;
};

vector<Proceso> cargarCSV(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo " + nombreArchivo);
    }
    
    string linea;
    vector<Proceso> procesos;
    
    getline(archivo, linea);
    
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        
        stringstream ss(linea);
        Proceso p;
        string temp;
        
        if (!getline(ss, p.id, ',')) continue;
        if (!getline(ss, temp, ',')) continue;
        p.ti = stoi(temp);
        if (!getline(ss, temp, ',')) continue;
        p.t = stoi(temp);
        
        procesos.push_back(p);
    }
    
    archivo.close();
    return procesos;
}

void calcularMetricas(vector<Proceso>& procesos) {
    for (auto& p : procesos) {
        p.T = p.tf - p.ti;
        p.E = p.T - p.t;
        p.I = (p.T > 0) ? (double)p.t / p.T : 0.0;
    }
}

void mostrarTabla(const string& titulo, const vector<Proceso>& procesos, double tiempo_ms) {
    cout << "\n========================================" << endl;
    cout << "  " << titulo << endl;
    cout << "  Tiempo de computo: " << fixed << setprecision(6) << tiempo_ms << " ms" << endl;
    cout << "========================================" << endl;
    
    cout << left << setw(6) << "ID" 
         << setw(8) << "ti" 
         << setw(8) << "t" 
         << setw(8) << "tf" 
         << setw(8) << "T" 
         << setw(8) << "E" 
         << "I" << endl;
    cout << string(54, '-') << endl;
    
    double sumaT = 0, sumaE = 0, sumaI = 0;
    
    for (const auto& p : procesos) {
        cout << left << setw(6) << p.id 
             << setw(8) << p.ti 
             << setw(8) << p.t 
             << setw(8) << p.tf 
             << setw(8) << p.T 
             << setw(8) << p.E 
             << fixed << setprecision(4) << p.I << endl;
        
        sumaT += p.T;
        sumaE += p.E;
        sumaI += p.I;
    }
    
    int n = procesos.size();
    cout << "\nPromedios:" << endl;
    cout << "  T = " << fixed << setprecision(2) << sumaT / n << endl;
    cout << "  E = " << fixed << setprecision(2) << sumaE / n << endl;
    cout << "  I = " << fixed << setprecision(4) << sumaI / n << endl;
    cout << "========================================\n" << endl;
}

vector<Proceso> ejecutarFIFO(const vector<Proceso>& entrada) {
    int n = entrada.size();
    vector<bool> completado(n, false);
    vector<Proceso> resultado;
    resultado.reserve(n);
    
    vector<Proceso> procesos = entrada;
    int tiempoActual = 0;
    int procesosCompletados = 0;
    
    while (procesosCompletados < n) {
        vector<int> disponibles;
        
        for (int i = 0; i < n; i++) {
            if (!completado[i] && procesos[i].ti <= tiempoActual) {
                disponibles.push_back(i);
            }
        }
        
        if (disponibles.empty()) {
            int siguienteTiempo = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!completado[i]) {
                    siguienteTiempo = min(siguienteTiempo, procesos[i].ti);
                }
            }
            tiempoActual = siguienteTiempo;
            continue;
        }
        
        sort(disponibles.begin(), disponibles.end(), [&](int a, int b) {
            return procesos[a].id < procesos[b].id;
        });
        
        int idx = disponibles.front();
        Proceso p = procesos[idx];
        
        tiempoActual = max(tiempoActual, p.ti) + p.t;
        p.tf = tiempoActual;
        
        resultado.push_back(p);
        completado[idx] = true;
        procesosCompletados++;
    }
    
    return resultado;
}

vector<Proceso> ejecutarLIFO(const vector<Proceso>& entrada) {
    int n = entrada.size();
    vector<bool> completado(n, false);
    vector<Proceso> resultado;
    resultado.reserve(n);
    
    vector<Proceso> procesos = entrada;
    int tiempoActual = 0;
    int procesosCompletados = 0;
    
    while (procesosCompletados < n) {
        vector<int> disponibles;
        
        for (int i = 0; i < n; i++) {
            if (!completado[i] && procesos[i].ti <= tiempoActual) {
                disponibles.push_back(i);
            }
        }
        
        if (disponibles.empty()) {
            int siguienteTiempo = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!completado[i]) {
                    siguienteTiempo = min(siguienteTiempo, procesos[i].ti);
                }
            }
            tiempoActual = siguienteTiempo;
            continue;
        }
        
        sort(disponibles.begin(), disponibles.end(), [&](int a, int b) {
            return procesos[a].id > procesos[b].id;
        });
        
        int idx = disponibles.front();
        Proceso p = procesos[idx];
        
        tiempoActual = max(tiempoActual, p.ti) + p.t;
        p.tf = tiempoActual;
        
        resultado.push_back(p);
        completado[idx] = true;
        procesosCompletados++;
    }
    
    return resultado;
}

vector<Proceso> ejecutarRoundRobin(const vector<Proceso>& entrada, int quantum) {
    int n = entrada.size();
    vector<Proceso> procesos = entrada;
    
    sort(procesos.begin(), procesos.end(), [](const Proceso& a, const Proceso& b) {
        return a.ti < b.ti;
    });
    
    queue<int> cola;
    vector<int> tiempoRestante(n);
    for (int i = 0; i < n; i++) {
        tiempoRestante[i] = procesos[i].t;
    }
    
    int tiempoActual = 0;
    int indice = 0;
    vector<Proceso> resultado;
    resultado.reserve(n);
    
    while (indice < n && procesos[indice].ti <= tiempoActual) {
        cola.push(indice);
        indice++;
    }
    
    if (cola.empty() && indice < n) {
        tiempoActual = procesos[indice].ti;
        cola.push(indice);
        indice++;
    }
    
    while (!cola.empty()) {
        int idx = cola.front();
        cola.pop();
        
        Proceso p = procesos[idx];
        int tiempoEjecucion = min(quantum, tiempoRestante[idx]);
        tiempoActual = max(tiempoActual, p.ti) + tiempoEjecucion;
        tiempoRestante[idx] -= tiempoEjecucion;
        
        while (indice < n && procesos[indice].ti <= tiempoActual) {
            cola.push(indice);
            indice++;
        }
        
        if (tiempoRestante[idx] > 0) {
            cola.push(idx);
        } else {
            p.tf = tiempoActual;
            resultado.push_back(p);
        }
        
        if (cola.empty() && indice < n) {
            tiempoActual = procesos[indice].ti;
            cola.push(indice);
            indice++;
        }
    }
    
    return resultado;
}

void compararPromediosT(const vector<Proceso>& fifo, const vector<Proceso>& lifo, const vector<Proceso>& rr) {
    auto calcularPromT = [](const vector<Proceso>& v) {
        double suma = 0;
        for (const auto& p : v) 
        suma += p.T;
        return suma / v.size();
    };
    
    double promTFifo = calcularPromT(fifo);
    double promTLifo = calcularPromT(lifo);
    double promTRR = calcularPromT(rr);
    
    vector<pair<double, string>> ranking = {
        {promTFifo, "FIFO"}, {promTLifo, "LIFO"}, {promTRR, "RR"}
    };
    sort(ranking.begin(), ranking.end());
    
    cout << "\n========================================" << endl;
    cout << "      COMPARACION PROMEDIO T" << endl;
    cout << "      (menor es mejor)" << endl;
    cout << "========================================" << endl;
    
    for (int i = 0; i < 3; i++) {
        cout << (i + 1) << ". " << ranking[i].second 
             << ": " << fixed << setprecision(2) << ranking[i].first << endl;
    }
    
    cout << "\n>> MEJOR METODO: " << ranking[0].second << endl;
    cout << "========================================\n" << endl;
}

int programa_main() {
    cout << "\n========================================" << endl;
    cout << "   SISTEMAS OPERATIVOS - PLANIFICACION" << endl;
    cout << "========================================\n" << endl;
    
    vector<Proceso> procesos;
    
    try {
        cout << ">> Cargando archivo data.csv..." << endl;
        procesos = cargarCSV("data.csv");
        cout << ">> Archivo cargado: " << procesos.size() << " procesos" << endl;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    cout << "\n>> Leyendo datos de procesos..." << endl;
    cout << "   Procesos: ";
    for (size_t i = 0; i < procesos.size(); i++) {
        cout << procesos[i].id;
        if (i < procesos.size() - 1) cout << ", ";
    }
    cout << endl;
    
    const int quantum = 4;
    cout << "\n>> Quantum para Round Robin: Q = " << quantum << endl;
    
    cout << "\n>> Inicializando lista de metodos..." << endl;
    
    cout << "\n========================================" << endl;
    cout << "  EJECUCION DE ALGORITMOS" << endl;
    cout << "========================================\n" << endl;
    
    cout << ">> Empezando temporizador FIFO..." << endl;
    auto t0 = high_resolution_clock::now();
    cout << ">> Corriendo run_fifo(procs)..." << endl;
    vector<Proceso> fifo = ejecutarFIFO(procesos);
    cout << ">> Deteniendo temporizador FIFO..." << endl;
    auto t1 = high_resolution_clock::now();
    cout << ">> Calculando metricas tf, T, E, I..." << endl;
    calcularMetricas(fifo);
    cout << ">> Guardando metricas FIFO..." << endl;
    double tFifo = duration<double, milli>(t1 - t0).count();
    
    cout << "\n>> Empezando temporizador LIFO..." << endl;
    auto t2 = high_resolution_clock::now();
    cout << ">> Corriendo run_lifo(procs)..." << endl;
    vector<Proceso> lifo = ejecutarLIFO(procesos);
    cout << ">> Deteniendo temporizador LIFO..." << endl;
    auto t3 = high_resolution_clock::now();
    cout << ">> Calculando metricas tf, T, E, I..." << endl;
    calcularMetricas(lifo);
    cout << ">> Guardando metricas LIFO..." << endl;
    double tLifo = duration<double, milli>(t3 - t2).count();
    
    cout << "\n>> Empezando temporizador RR..." << endl;
    auto t4 = high_resolution_clock::now();
    cout << ">> Corriendo run_rr(procs, Q)..." << endl;
    vector<Proceso> rr = ejecutarRoundRobin(procesos, quantum);
    cout << ">> Deteniendo temporizador RR..." << endl;
    auto t5 = high_resolution_clock::now();
    cout << ">> Calculando metricas tf, T, E, I..." << endl;
    calcularMetricas(rr);
    cout << ">> Guardando metricas RR..." << endl;
    double tRR = duration<double, milli>(t5 - t4).count();
    
    cout << "\n>> Imprimiendo tablas..." << endl;
    mostrarTabla("FIFO", fifo, tFifo);
    mostrarTabla("LIFO", lifo, tLifo);
    mostrarTabla("ROUND ROBIN (Q=4)", rr, tRR);
    
    cout << ">> Comparando promedio T de los 3 metodos..." << endl;
    compararPromediosT(fifo, lifo, rr);
    
    cout << ">> Programa finalizado correctamente." << endl;
    
    return 0;
}