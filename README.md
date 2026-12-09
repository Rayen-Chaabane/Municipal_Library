# 📚 Bibliothèque Municipale

## 1. Présentation du projet

Ce projet consiste à développer une application de gestion d'une bibliothèque municipale en langage C.

Il permet de gérer les livres, les adhérents, les emprunts, les réservations, l'historique des opérations et les pénalités.

L'objectif est de mettre en pratique les concepts de programmation en C, notamment les structures de données, la gestion dynamique de la mémoire, la manipulation des fichiers et le travail en équipe.

## 2. Fonctionnalités

- **Gestion des livres :** ajout, affichage, recherche, modification et suppression.
- **Gestion des adhérents :** gestion des membres de la bibliothèque.
- **Gestion des emprunts :** suivi des emprunts et des retours.
- **Gestion des réservations :** organisation des demandes de réservation.
- **Historique :** conservation des opérations effectuées.
- **Pénalités :** gestion des pénalités liées aux retards.

## 3. Structures de données utilisées

### 📚 Pile — Livres

La pile est utilisée dans la gestion des livres.

Elle fonctionne selon le principe LIFO (*Last In, First Out*), où le dernier élément ajouté est le premier à être retiré.

Ce choix permet de mettre en pratique les opérations fondamentales d'une pile, telles que l'insertion et le retrait d'éléments, dans le module de gestion des livres.

### 🔗 Liste simplement chaînée — Adhérents et emprunts

La liste simplement chaînée est utilisée pour gérer les adhérents et les emprunts.

Elle permet :
- D'ajouter et de supprimer des éléments dynamiquement.
- De parcourir les données.
- De gérer un nombre variable d'enregistrements.

Ce choix est adapté à des données dont le nombre peut évoluer pendant l'utilisation de l'application.

### 🔄 File — Réservations, historique et pénalités

La file fonctionne selon le principe FIFO (*First In, First Out*), où le premier élément ajouté est le premier à être traité.

Elle est utilisée dans les modules de réservations, d'historique et de pénalités.

Ce choix permet de mettre en pratique une organisation séquentielle des éléments et de respecter leur ordre de traitement.

## 4. Architecture du projet

```text
Municipal_Library/
├── include/
│   ├── common.h
│   ├── book.h
│   ├── member.h
│   ├── loan.h
│   ├── reservation.h
│   ├── historique2.h
│   ├── penalities.h
│   └── search.h
├── src/
│   ├── main.c
│   ├── book.c
│   ├── member.c
│   ├── loan.c
│   ├── reservation.c
│   ├── historique2.c
│   ├── penalties.c
│   └── search.c
├── data/
│   ├── books.txt
│   ├── members.txt
│   ├── loans.txt
│   ├── reservations.txt
│   └── historique.txt
├── .gitignore
├── README.md
└── biblio
```

- `include/` : déclarations et structures.
- `src/` : implémentation des fonctionnalités.
- `data/` : sauvegarde persistante des données.
- `biblio` : exécutable du programme.

## 5. Exécution

Dans un terminal, depuis le dossier du projet :

**Lancer directement :**

```bash
./biblio
```

Si l'exécutable n'existe pas ou ne fonctionne pas, compiler avec GCC :

```bash
gcc src/*.c -Iinclude -o biblio
```

Puis lancer :

```bash
./biblio
```

## 6. Sauvegarde des données

Les informations sont conservées dans des fichiers texte du dossier `data/`, permettant leur sauvegarde et leur réutilisation entre plusieurs exécutions.

## 7. Apports du projet et travail en équipe

Ce projet nous a permis d'améliorer notre maîtrise du langage C, des structures de données, de la gestion mémoire et des fichiers.

Nous avons également développé des compétences essentielles en travail collaboratif, notamment :

- Répartition des tâches et intégration des modules.
- Utilisation de Git et GitHub : commits, branches et partage du code.
- Gestion du temps, organisation et respect des étapes du projet.
- Communication et résolution collective des problèmes.

Cette expérience nous a permis de mieux comprendre les exigences d'un projet informatique réalisé en équipe.

## 8. Remerciements

Nous remercions notre professeur pour son accompagnement et les connaissances transmises tout au long de ce projet.

Ce travail représente une expérience enrichissante, tant sur le plan technique que collaboratif, et constitue une étape importante dans notre formation d'ingénieurs.

---
[![Architecture diagram](https://gitdiagram.com/diagram-badge.svg)](https://gitdiagram.com/rayen-chaabane/municipal_library?utm_source=readme&utm_medium=badge)
**Projet réalisé dans le cadre de notre formation en informatique.**
