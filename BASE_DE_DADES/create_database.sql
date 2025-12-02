CREATE TABLE cursos_grups (
    id_curs INTEGER PRIMARY KEY AUTO_INCREMENT,
    nom_curs VARCHAR(100) NOT NULL,
    descripcio TEXT,
    data_inici DATE NOT NULL,
    data_fi DATE NOT NULL,
    actiu BOOLEAN DEFAULT TRUE
);

CREATE TABLE usuaris (
    id_usuari INTEGER PRIMARY KEY AUTO_INCREMENT,
    tipus_usuari TEXT NOT NULL CHECK(tipus_usuari IN ('alumne', 'professor', 'personal_serveis')),
    nom VARCHAR(100) NOT NULL,
    cognoms VARCHAR(100) NOT NULL,
    email VARCHAR(150) UNIQUE NOT NULL,
    telefon VARCHAR(15),
    data_alta DATE NOT NULL,
    actiu BOOLEAN DEFAULT TRUE,
    id_curs INTEGER,
    FOREIGN KEY (id_curs) REFERENCES cursos_grups(id_curs)
);

CREATE TABLE targetes (
    id_targeta INTEGER PRIMARY KEY AUTO_INCREMENT,
    id_usuari INTEGER NOT NULL,
    uid_targeta VARCHAR(50) UNIQUE NOT NULL,
    data_activacio DATE NOT NULL,
    data_desactivacio DATE NULL,
    activa BOOLEAN DEFAULT TRUE,
    FOREIGN KEY (id_usuari) REFERENCES usuaris(id_usuari) ON DELETE CASCADE
);

CREATE TABLE dispositius (
    id_dispositiu INTEGER PRIMARY KEY AUTO_INCREMENT,
    ubicacio VARCHAR(100) NOT NULL,
    descripcio TEXT,
    data_instalacio DATE NOT NULL,
    actiu BOOLEAN DEFAULT TRUE
);



CREATE TABLE registres (
    id_registre INTEGER PRIMARY KEY AUTO_INCREMENT,
    id_targeta INTEGER NOT NULL,
    id_dispositiu INTEGER NOT NULL,
    data_hora DATETIME NOT NULL,
    tipus_registre ENUM('entrada', 'sortida') NOT NULL,
    confirmat BOOLEAN DEFAULT FALSE,
    data_creacio TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (id_targeta) REFERENCES targetes(id_targeta) ON DELETE CASCADE,
    FOREIGN KEY (id_dispositiu) REFERENCES dispositius(id_dispositiu) ON DELETE CASCADE
);

CREATE TABLE faltes (
    id_falta INTEGER PRIMARY KEY AUTO_INCREMENT,
    id_usuari INTEGER NOT NULL,
    id_curs INTEGER NOT NULL,
    data_falta DATE NOT NULL,
    tipus_falta ENUM('assistencia', 'puntualitat') NOT NULL,
    justificada BOOLEAN DEFAULT FALSE,
    motiu TEXT,
    data_justificacio DATE NULL,
    data_creacio TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (id_usuari) REFERENCES usuaris(id_usuari) ON DELETE CASCADE,
    FOREIGN KEY (id_curs) REFERENCES cursos_grups(id_curs) ON DELETE CASCADE
);

CREATE TABLE alertes (
    id_alerta INTEGER PRIMARY KEY AUTO_INCREMENT,
    id_falta INTEGER NOT NULL,
    tipus_alerta ENUM('20% faltes', '50% faltes', 'altre') NOT NULL,
    percentatge_faltes DECIMAL(5,2) NOT NULL,
    data_alerta DATE NOT NULL,
    llegida BOOLEAN DEFAULT FALSE,
    data_creacio TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (id_falta) REFERENCES faltes(id_falta) ON DELETE CASCADE
);


CREATE TABLE permisos (
    id_permis INTEGER PRIMARY KEY AUTO_INCREMENT,
    tipus_usuari ENUM('alumne', 'professor', 'personal_serveis') NOT NULL,
    id_dispositiu INTEGER NOT NULL,
    permès BOOLEAN DEFAULT TRUE,
    data_creacio TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (id_dispositiu) REFERENCES dispositius(id_dispositiu) ON DELETE CASCADE
);

CREATE TABLE dies_lectius (
    id_dia_lectiu INTEGER PRIMARY KEY AUTO_INCREMENT,
    id_curs INTEGER NOT NULL,
    data DATE NOT NULL,
    es_lectiu BOOLEAN DEFAULT TRUE,
    FOREIGN KEY (id_curs) REFERENCES cursos_grups(id_curs) ON DELETE CASCADE
);

CREATE TABLE horari (
    id_horari INT PRIMARY KEY AUTO_INCREMENT,
    id_curs INT NOT NULL,
    dia_setmana ENUM('Dilluns', 'Dimarts', 'Dimecres', 'Dijous', 'Divendres') NOT NULL,
    aula VARCHAR(20) NOT NULL,
    assignatura VARCHAR(100) NOT NULL,
    hora_inici TIME NOT NULL,
    hora_fi TIME NOT NULL,
    UNIQUE KEY unique_horari_grup (id_curs, dia_setmana, hora_inici),
    FOREIGN KEY (id_curs) REFERENCES cursos_grups(id_curs) ON DELETE CASCADE
);
