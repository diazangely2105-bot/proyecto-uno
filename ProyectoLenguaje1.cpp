#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

/*Estructura para los datos de los alumnos*/
struct estudiante229 {
    string nombre229;
    float n1229, n229, n3229, n4229, promedio229;
};

/*Estructura para el aula, agrupa variables*/
struct aula229 {
    string seccion229, ano229, delegado229; 
    vector<estudiante229> lista229; 
};

/*Vector global de las aulas*/ 
vector<aula229> laaula229;

/*Funcion para sacar el promedio*/
void calpromedio229(estudiante229* e229) {
    float suma229 = e229->n1229 + e229->n229 + e229->n3229 + e229->n4229;
    e229->promedio229 = suma229 / 4.0;
}

/*guardar txt void no devuelve ningun valor*/
void guardatexto229() {
    ofstream archivo229("Mis Estudiantes.txt");
    for (int i229 = 0; i229 < laaula229.size(); i229++) {
        archivo229 << "aula|" << laaula229[i229].seccion229 << "|" << laaula229[i229].ano229 << "|" << laaula229[i229].delegado229 << endl;
        
        for (int j229 = 0; j229 < laaula229[i229].lista229.size(); j229++) {
            estudiante229 temp229 = laaula229[i229].lista229[j229];
            archivo229 << "est|" << temp229.nombre229 << "|" << temp229.n1229 << "|" << temp229.n229 << "|" << temp229.n3229 << "|" << temp229.n4229 << "|" << temp229.promedio229 << endl;
        }
    }
    archivo229.close();
}

/*funcion para cargar los datos cuando abrimos el programa*/
void cargardatos229() {
    ifstream archivo229("Mis Estudiantes.txt");
    if (archivo229.is_open()) {
        string linea229;
        while (getline(archivo229, linea229)) {
            stringstream ss229(linea229);
            string tipo229;
            getline(ss229, tipo229, '|');

            if (tipo229 == "aula") {
                aula229 a229;
                getline(ss229, a229.seccion229, '|'); getline(ss229, a229.ano229, '|'); getline(ss229, a229.delegado229, '|');
                laaula229.push_back(a229);

            } else if (tipo229 == "est") {
                estudiante229 e229;
                string n1, n2, n3, n4, p;
                getline(ss229, e229.nombre229, '|');
                getline(ss229, n1, '|'); e229.n1229 = atof(n1.c_str()); getline(ss229, n2, '|'); e229.n229 = atof(n2.c_str()); getline(ss229, n3, '|'); e229.n3229 = atof(n3.c_str()); getline(ss229, n4, '|'); e229.n4229 = atof(n4.c_str());
                getline(ss229, p, '|'); e229.promedio229 = atof(p.c_str());
                
                laaula229.back().lista229.push_back(e229);
            }
        }
        archivo229.close();
    }
}

/*Funcion para la condicional de la nota*/
float validarNota229() {
    float nota229;
    cin >> nota229;
    while (nota229 < 0 || nota229 > 20) {
        cout << "Error! La nota debe ser entre 0 y 20. Ponla otra vez: ";
        cin >> nota229;
    }
    return nota229;
}

// Funcion para editar notas 
void edicion229() {
    string buscarNombre229, buscarSeccion229;
    bool encontrado229 = false;

    cout << "Escribe la Materia/Seccion del aula: ";
    getline(cin, buscarSeccion229);
    cout << "Escribe el nombre del alumno a editar: ";
    getline(cin, buscarNombre229);
    
    for (int i229 = 0; i229 < laaula229.size(); i229++) {
        // Primero verificamos si es la sección correcta
        if (laaula229[i229].seccion229 == buscarSeccion229) {
            
            for (int j229 = 0; j229 < laaula229[i229].lista229.size(); j229++) {
                // Luego buscamos al alumno dentro de esa sección
                if (laaula229[i229].lista229[j229].nombre229 == buscarNombre229) {
                    cout << "\n Alumno encontrado en " << buscarSeccion229 << " " << endl;
                    cout << "Nueva Nota 1: "; laaula229[i229].lista229[j229].n1229 = validarNota229();
                    cout << "Nueva Nota 2: "; laaula229[i229].lista229[j229].n229 = validarNota229();
                    cout << "Nueva Nota 3: "; laaula229[i229].lista229[j229].n3229 = validarNota229();
                    cout << "Nueva Nota 4: "; laaula229[i229].lista229[j229].n4229 = validarNota229();
                    
                    calpromedio229(&laaula229[i229].lista229[j229]); 
                    guardatexto229(); 
                    cout << "Listo! Nota editada correctamente." << endl;
                    encontrado229 = true;
                    return; // Salimos de la funcion
                }
            }
        }
    }

    if (!encontrado229) {
        cout << "Error: No se encontro al alumno '" << buscarNombre229 << "' en la seccion '" << buscarSeccion229 << "'." << endl;
    }
}


/*funcion para crear el archivo pdf con html*/
void creahtml229() {
    ofstream pdf229("Mis Estudiantes.html");
    pdf229 << "<html><head><style>" << "body { font-family: 'serif'; padding: 30px; }"
              << "table { width: 100%; border-collapse: collapse; }" << "th, td { border: 1px solid black; padding: 10px; text-align: center; }"
              << "th { background: #dfdddd; }" << "</style></head><body>" << endl;

    pdf229 << "<h1 style='text-align: center;'>Notas Estudiantiles</h1>" << endl;

    for (int i229 = 0; i229 < laaula229.size(); i229++) {
        pdf229 << "<div>" << endl;
        pdf229 << "<h2>Aula: " << laaula229[i229].seccion229 << " | Año: " << laaula229[i229].ano229 << "</h2>" << endl;
        pdf229 << "<h3>Delegado: " << laaula229[i229].delegado229 << "</h3>" << endl;
        pdf229 << "</div>" << endl;

        /*ordenar la tabla*/
        pdf229 << "<table><tr><th>Estudiante</th><th>Nota 1</th><th>Nota 2</th><th>Nota 3</th><th>Nota 4</th><th>Estado</th><th>Promedio</th></tr>" << endl;

        for (int j229 = 0; j229 < laaula229[i229].lista229.size(); j229++) {
            estudiante229 e = laaula229[i229].lista229[j229];

            /*colores a los numeros*/
            string color229 = (e.promedio229 >= 10) ? "green" : "red";
            string estado229 = (e.promedio229 >= 10) ? "APROBADO" : "REPROBADO";

            pdf229 << "<tr>" << endl;
            pdf229 << "<td>" << e.nombre229 << "</td><td>" << e.n1229 << "</td><td>" << e.n229 << "</td><td>" 
                      << e.n3229 << "</td><td>" << e.n4229 << "</td>"
                      << "<td style='color:" << color229 << "; font-weight: bold;'>" << estado229 << "</td>" // Columna Estado
                      << "<td style='color:" << color229 << "; font-weight: bold;'>" << e.promedio229 << "</td></tr>" << endl; // Promedio coloreado
        }
        pdf229 << "</table><br><hr>" << endl;
    }

    pdf229 << "</body></html>" << endl;
    pdf229.close();
    cout << "\nActualizacion con exito!" << endl;
}

/*Menu principal*/
int main() {
    cargardatos229(); 
    int opcion229 = -1;

    while (opcion229 != 0) {
        cout << "\n============================" << endl;
        cout << " --- SISTEMA PARA NOTAS --- " << endl;
        cout << "============================" << endl;
        cout << "1. Crear Aula e Inscribir " << endl;
        cout << "2. Ver Lista en Pantalla" << endl;
        cout << "3. Editar una Nota" << endl;
        cout << "4. Actualizar " << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: "; cin >> opcion229;
        cin.ignore(); 

        if (opcion229 == 1) {
            aula229 nueva229;
            cout << "Materia y Seccion: "; getline(cin, nueva229.seccion229);
            cout << "Ano: "; getline(cin, nueva229.ano229);
            cout << "Nombre del Delegado: "; getline(cin, nueva229.delegado229);
            
            int cuantos229;
            cout << "Cuantos alumnos son?: "; cin >> cuantos229; cin.ignore();
            
            for (int i229 = 0; i229 < cuantos229; i229++) {
                estudiante229 est229;
                cout << "Nombre alumno " << i229+1 << ": "; getline(cin, est229.nombre229);
                cout << "Nota 1: "; est229.n1229 = validarNota229();
                cout << "Nota 2: "; est229.n229 = validarNota229();
                cout << "Nota 3: "; est229.n3229 = validarNota229();
                cout << "Nota 4: "; est229.n4229 = validarNota229(); cin.ignore();
                
                calpromedio229(&est229); 
                nueva229.lista229.push_back(est229);
            }
            laaula229.push_back(nueva229);
            guardatexto229();
        }
        else if (opcion229 == 2) {
            for (int i229 = 0; i229 < laaula229.size(); i229++) {
                cout << "\nAula: " << laaula229[i229].seccion229 << " | Año: " << laaula229[i229].ano229 << endl;
                for (int j229 = 0; j229 < laaula229[i229].lista229.size(); j229++) {
                    cout << " - " << laaula229[i229].lista229[j229].nombre229 << ": " << laaula229[i229].lista229[j229].promedio229 << endl;
                }
            }
        }
        else if (opcion229 == 3) {
            edicion229();
        }
        else if (opcion229 == 4) {
            creahtml229();
        }
    }

    return 0;
}