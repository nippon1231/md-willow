# Makefile pour jeu de plateforme SGDK

# Assurez-vous que la variable d'environnement GDK pointe vers votre installation SGDK
# Par exemple: set GDK=C:\sgdk

# Nom du projet
PROJECT = willow

# Fichiers sources
SRC_DIR = src
RES_DIR = res
INC_DIR = inc

# Le reste est géré par le Makefile de SGDK
include $(GDK)/makefile.gen
