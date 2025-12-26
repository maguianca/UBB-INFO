class Gramatica:
    def __init__(self, fisier_gramatica):
        self.fisier = fisier_gramatica
        self.reguli = {}
        self.citeste_gramatica()

    def citeste_gramatica(self):
        try:
            with open(self.fisier, 'r') as f:
                for linie in f:
                    linie = linie.strip()
                    if not linie:
                        continue
                    if "->" in linie:
                        membru_stang, membru_drept = linie.split("->")
                    neterminal = membru_stang.strip()
                    productie = membru_drept.strip()

                    if len(neterminal) != 1 or neterminal.isupper()==False:
                        print("Eroare neterminal")
                        exit()

                    if neterminal not in self.reguli:
                        self.reguli[neterminal] = []

                    self.reguli[neterminal].append(productie)

            print(f" Fisier incarcat'{self.fisier}'.\n")

        except FileNotFoundError:
            print("Eroare")
            exit()

    def afiseaza_reguli_pentru(self, neterminal_cautat):
        if neterminal_cautat in self.reguli:
            lista_productii = self.reguli[neterminal_cautat]
            print(f"Regulile pentru neterminalul '{neterminal_cautat}':")
            for productie in lista_productii:
                print(f"{neterminal_cautat} -> {productie}")
        else:
            print(f"Nu exista reguli")


def main():
    nume_fisier = "gramatica.txt"
    G = Gramatica(nume_fisier)
    input_v= input("Introduceti neterminalul ").strip()

    if len(input_v) > 0:
        neterminal = input_v[0]
        if neterminal.islower()==True:
            print("Nu este neterminal")
            return
        G.afiseaza_reguli_pentru(neterminal)
    else:
        print("Nu ati introdus nimic.")


if __name__ == "__main__":
    main()