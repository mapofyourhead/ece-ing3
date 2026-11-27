   -- Liste de requêtes;
   -- commandes peuvent etre sur la meme ligne

    -- 1. Lister la table fournisseurs 

    SELECT * -- * remplace TOUT
    FROM Fournisseurs; 

    -- 2. Lister les numéros et noms des fournisseurs

    SELECT fno,nom FROM fournisseurs;

    -- 3. Lister les différentes désignations de produits

    SELECT DISTINCT design
     FROM produits;

    -- 4. Lister les données sur les produits dont le poids est supérieure à 15
    SELECT * 
    FROM Produits 
    WHERE poids > 15;

    -- 5. Lister les désignations de produits différents dont le poids est supérieure à 15

    SELECT DISTINCT design
    FROM produits
    WHERE poids > 15;

    -- 6. Lister les produits dont le poids est compris entre 15 et 40

    SELECT * 
    FROM Produits 
    WHERE poids >= 15 AND poids <=40; 

    -- OR 
    -- WHERE poids BETWEEN 15 AND 40, 2 contraintes vs 1

    -- 7. Lister les fournisseurs habitant Lille, Lyon ou Nice

    SELECT *
    WHERE fournisseurs
    WHERE ville IN ("Lille", "Lyon", "Nice");

    -- OR 

    SELECT *
    FROM Fournisseurs
    WHERE ville = "Lille" OR ville = "Lyon" OR ville = "Nice";

    -- 8. Lister les produits dont le poids n’est pas compris entre 15 et 35

    SELECT *
    FROM Produits
    WHERE poids NOT BETWEEN 15 AND 35;

    -- 9. Lister les fournisseurs dont le nom ne commence pas par ‘d’

    SELECT * fournisseurs
    WHERE nom NOT LIKE "%d" ; -- %d ; %d%

    -- 10. Lister les fournisseurs dont l’adresse n’est pas renseignée

    SELECT *
    FROM Fournisseurs
    WHERE adresse IS NULL ;

    -- 11. Lister les fournisseurs dont l’adresse est renseignée

    SELECT *
    FROM Fournisseurs
    WHERE adresse IS NOT NULL ;

    -- 12. Afficher les produits rouge ou verts ou bleus triés sur le nom croissant et la couleur décroissante
    SELECT *
    FROM produits
    WHERE couleur IN ("rouge", "vert", "bleu")
    ORDER BY design ASC, couleur DESC; -- premier tri prioritaire
    -- ASC = ascending

    -- 13. Afficher les produits et leurs couleurs avec des noms de colonnes compréhensibles

    SELECT design AS "Nom du produit", couleur AS "Couleur du Produit"
    FROM produits;

    -- 14. Lister le produit cartésien fournisseur * produits

    SELECT *
    FROM Fournisseurs, Produits ;

    -- 15. Lister les noms des fournisseurs avec les numéros de produits commandés ainsi que la qualité commandée

    SELECT Fournisseurs.nom, Commandes.pno, Commandes.qute
    FROM Fournisseurs , Commandes

    WHERE Fournisseurs.fno = Commandes.fno -- jointure

    -- version SQL2

    SELECT Founrisseurs.nom, Commandes.pno, Commandes.qute
    FROM Fournisseurs JOIN Commandes ON Fournisseurs.fno = Commandes.fno 
    -- joins as sorts so quicker

    -- 16. Utilisation des synonymes de noms de tables

    SELECT F.nom, C.pno, C.qute -- SE FAIT A LA FIN
    FROM Fournisseurs AS F , Commandes AS C -- synonymes pour les tables -- premiere close qui est executee, as OPTIONNEL
    WHERE F.fno = C.fno -- jointure

    -- 17. Lister les couples (nom de fournisseur, nom de produit) en commande

    SELECT F.nom, P.design
    FROM Fournisseurs F, Produits P, Commandes C -- 3 tables donc 2 jointures
    WHERE F.fno = C.fno AND C.pno = P.pno

    -- 18. Lister les couples de références de fournisseurs situés dans la même ville 

    SELECT F1.fno, F2.fno
    FRoM Fournisseurs F1, Fournisseurs F2
    WHERE F1.ville = F2.ville AND F1.fno > F2.fno

    -- 19. Afficher tous les produits de moins de 20kg avec les quantités en cours de commande si possible.

    SELECT P.design, C.qute
    FROM Produits P, Commandes CommandesWHERE P.pno = C.pno AND P.poids < 20

    -- 20. Afficher les produits qui ne sont pas commandés

    SELECT * 
    FROM Produits
    WHERE pno NOT IN (SELECT pno
                       FROM Commandes);

    -- 21. Donner Prix des produits avec une TVA à 20,6%

    SELECT pno, prix*1,206 AS PrixTTC
    FROM Produits


    -- 22. Donner le volume financier commandé pour les commandes de moins de 10 articles

    SELECT Commandes.cno , Commandes.qute*Produits.prix AS VolumeFinancier
    FROM Commandes , Produits
    WHERE Commandes.pno = Produits.pno AND Commandes.qute < 10

    -- 23. Compter le nombre de commandes 

    SELECT COUNT(*)
    FROM Commandes;

    -- 24. Afficher la somme de toutes les qualités commandées

    SELECT SUM(qute)
    FROM Commandes;

    -- 25. Compter les noms de fournisseurs différents

    SELECT COUNT(DISTINCT nom)
    FROM Fournisseurs

    -- 26. Compter le nombre de livraisons du produit numéro 102

    SELECT COUNT(*)
    FROM Commandes
    WHERE pno = 102

    -- 27. Récupérer toutes les statistiques sur les quantités en commande

    SELECT COUNT(*), SUM(qute), MAX(qute), MIN(qute), AVG(qute)
    FROM Commandes;

    -- 28. Afficher la somme des quantités commandées à chaque fournisseur

    SELECT fno, SUM(qute)
    FROM Commandes
    GROUP BY fno;

    -- 29. Lister le nombre de commandes par fournisseur

    SELECT fno, COUNT(*)
    FROM Commandes
    GROUP BY fno -- marche avec having 

    -- 30. Lister les fournisseurs qui ont moins de 3 commandes

    SELECT fno, COUNT(*)
    FROM Commandes
    GROUP BY fno -- marche avec having 
    HAVING COUNT(*) > 3 -- filtre sur le groupe = HAVING, filtre sur le WHERE si dans xxx

    -- OR

    SELECT fno, COUNT(*) AS X
    FROM Commandes
    GROUP BY fno -- marche avec having 
    HAVING X > 3 -- filtre sur le groupe = HAVING, filtre sur le WHERE si dans xxx


    -- 31.  Lister les références des fournisseurs qui fournissent plus d’un produit

    SELECT Fournisseurs
    FROM Commandes
    GROUP BY fno 
    HAVING COUNT(DISTINCT pno) > 1

    -- 32. On s’intéresse ici qu’aux commandes dont le numéro est supérieure à 6 et, pour ces commandes, on souhaite lister 
    les noms des fournisseurs avec les quantités maximum commandées, dont la moyenne des quantités commandées est supérieure à 50, 
    le résultat doit être trié par ordre décroissant du nom de fournisseur
    
    SELECT Fournisseurs.nom , MAX(Commandes.qute)
    FROM Fournisseurs, Commandes
    WHERE Fournisseurs.fno = Commandes.fno AND Commandes.cno > 6
    GROUP BY Founrisseurs.fno
    HAVING AVG(commandes.qute) > 50
    ORDER BY Fournisseurs.nom DESC

    -- TOUTES LES COMMANDES AVEC LE BON ORDRE

    -- 33. Lister les fournisseurs qui habitent la même ville que le fournisseur 10

    SELECT *
    FROM Fournisseurs
    WHERE Ville = (SELECT VILLE 
                    FROM Fournisseurs
                    WHERE fno = 10);

    -- 34. Lister les fournisseurs d’au moins un des produits fournis par au moins un des fournisseurs d’un produit rouge

    SELECT fno
    FROM Commandes
    WHERE pno IN (SELECT pno
                    FROM Commandes
                    WHERE fno IN (SELECT fno 
                                    FROM Commandes
                                    WHERE pno IN (SELECT pno
                                                    FROM Produits
                                                    WHERE couleur = "rouge")));


    -- 35. Lister les noms des fournisseurs livrant tous les produits 

    SELECT fno 
    FROM Commandes
    GROUP BY fno 
    HAVING COUNT(DISTINCT pno) > (SELECT COUNT(*)
                                    FROM Produits );
    -- 36. Lister les références des fournisseurs livrant au moins un produit an quantité supérieure à chacun des produits livrés par fournisseur 19
    -- 37. Lister les références des fournisseurs livrant au moins un produit an quantité supérieure à n'importe quel quantité  des produits livrés par fournisseur 
    -- 38. Lister les numéros de produits dont le poids est supérieur à 20 ainsi que les produits commandés par le fournisseur 15