class memes() :
    def __init__(self,poisson,taille) :
        self.poisson = poisson 
        self.taille = taille

    def display(self):
        print(self.poisson,self.taille)




six = memes(poisson="fih",taille=4)

six.display()


    