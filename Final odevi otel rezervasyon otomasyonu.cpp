#include <iomanip> 
#include <cstring> 
#include <stdlib.h>
#include <conio.h>
#include <stdio.h> 
#include <fstream>                  
#include <iostream>

using namespace std;

struct Rezervasyon
{
	char ad[80];
	char soyad[80];
	char tc_no[12];
	char oda_no[5];
	char giris_tarihi[11];
	char cikis_tarihi[11];
	int kisi_sayisi;
	char telefon[12];
}; 

void RezervasyonEkle();
void RezervasyonListeleme();
void RezervasyonArama();
void RezervasyonSil();
void RezervasyonDuzenle();
int main(){
	
	char anamenu;
	do{
	system("cls");
	
	cout << "|------- OTEL REZERVASYON OTOMASYONU -------|" << endl ;
	cout << "|          Secim Yapiniz                    |" << endl ;
	cout << "|       1- Rezervasyon Ekleme               |" << endl ;
	cout << "|       2- Rezervasyon Listeleme            |" << endl ;
	cout << "|       3- Rezervasyon Arama (TC No ile)    |" << endl ;
	cout << "|       4- Rezervasyon Sil                  |" << endl ;
	cout << "|       5- Rezervasyon Duzenle              |" << endl ;
	cout << "|       0- Cikis                            |" << endl ;
	cout << "|-------------------------------------------|" << endl ;
    char secim;
	cin>> secim;
	
	switch(secim) 
	{
		case '1' : 
		{
		RezervasyonEkle();
		break;	
		}
		case '2' : 
		{
		 RezervasyonListeleme()	;
		 break;
		}
		case '3' : 
		{
		 RezervasyonArama()	;
		 break;
		}
		case '4' : 
		{
		 RezervasyonSil()	;
		 break;
		}
		case '5' : 
		{
		 RezervasyonDuzenle();
		 break;
		}
		case '0' : 
		{
		 cout << "Programdan cikiliyor..." << endl;
		 return 0;
		}
		default:
		{
			cout << "Gecersiz secim! Tekrar deneyin." << endl;
			break;
		}
	}
	
	if(secim != '0') {
		cout << "Ana menuye donmek icin: a basin, cikmak icin: c" <<endl ; 
		anamenu=getche();
	} else {
		anamenu = 'c';
	}
	
    }while(anamenu=='a');
     

return 0;
}

Rezervasyon rez;

void RezervasyonEkle()
{
	ofstream yaz("rezervasyon.dat",ios::binary |ios::app);
	char secim;
	int adet=0;
	
	do{
	system("cls");
	cout << "========== YENI REZERVASYON ==========" << endl;
	cout << "Musteri Adi: ";
	cin>> rez.ad;
	cout << "Musteri Soyadi: ";
	cin>> rez.soyad;
	cout << "TC Kimlik No (11 haneli): ";
	cin>> rez.tc_no;
	cout << "Oda No: ";
	cin>> rez.oda_no;
	cout << "Giris Tarihi (GG/AA/YYYY): ";
	cin>> rez.giris_tarihi;
	cout << "Cikis Tarihi (GG/AA/YYYY): ";
	cin>> rez.cikis_tarihi;
	cout << "Kisi Sayisi: ";
	cin>> rez.kisi_sayisi;
	cout << "Telefon No: ";
	cin>> rez.telefon;
	
	yaz.write((char*)&rez, sizeof(rez));	
	adet++;	
	
	cout << "\nRezervasyon basariyla eklendi!" << endl;
	cout << "Baska rezervasyon eklemek ister misiniz? (E/H): ";
	secim=getche();
	cout << endl;
	
	}while(secim=='e' || secim=='E');
	
	cout << adet << " adet rezervasyon eklendi." << endl;
	
	yaz.close();
}

void RezervasyonListeleme()
{
	system("cls");
	ifstream oku("rezervasyon.dat",ios::binary);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(rez);
	cout << "========== REZERVASYON LISTESI ==========" << endl;
	cout << "Toplam Rezervasyon Sayisi: "<< kayits << endl << endl;
	
	if(kayits>0)
	{
		oku.seekg(0,ios::beg);
		for(int i=0; i<kayits;i++)
		{
			oku.read((char*)&rez, sizeof(rez));	
		
			cout << "=== " << i+1 << ". REZERVASYON ===" << endl;
			cout << "Adi Soyadi: "<< rez.ad << " " << rez.soyad << endl;
			cout << "TC No: "<< rez.tc_no << endl;
			cout << "Oda No: "<< rez.oda_no << endl;
			cout << "Giris Tarihi: "<< rez.giris_tarihi << endl;
			cout << "Cikis Tarihi: "<< rez.cikis_tarihi << endl;
			cout << "Kisi Sayisi: "<< rez.kisi_sayisi << endl;
			cout << "Telefon: "<< rez.telefon << endl;
			cout << "-----------------------------------" << endl << endl;
		}
	}
	else
	cout << "Rezervasyon bulunamadi..." << endl;

	oku.close();
}

void RezervasyonArama()
{
	system("cls");
	ifstream oku("rezervasyon.dat",ios::binary);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(rez);

	cout << "========== REZERVASYON ARAMA ==========" << endl;
	cout << "Aranan Musterinin TC No'sunu Giriniz: ";
	char tc_no[12];
	cin>> tc_no;
 		
	if(kayits>0)
	{
		bool bulundu = false;
		oku.seekg(0,ios::beg);
		for(int i=0; i<kayits;i++)
		{
			oku.read((char*)&rez, sizeof(rez));
			
			if(strcmp(rez.tc_no,tc_no)==0)
			{
				bulundu = true;
				cout << "\n=== BULUNAN REZERVASYON ===" << endl;
				cout << "Adi Soyadi: "<< rez.ad << " " << rez.soyad << endl;
				cout << "TC No: "<< rez.tc_no << endl;
				cout << "Oda No: "<< rez.oda_no << endl;
				cout << "Giris Tarihi: "<< rez.giris_tarihi << endl;
				cout << "Cikis Tarihi: "<< rez.cikis_tarihi << endl;
				cout << "Kisi Sayisi: "<< rez.kisi_sayisi << endl;
				cout << "Telefon: "<< rez.telefon << endl;
				cout << "----------------------------" << endl;
		    }
		}
		
		if(!bulundu)
			cout << "\nBu TC No'ya ait rezervasyon bulunamadi." << endl;
	}
	else
	cout << "Rezervasyon bulunamadi..." << endl;

	oku.close();
}

void RezervasyonSil()
{
	system("cls");
	char tcno[12];
    char secim= ' ';
    bool var=false;
     
    ifstream oku("rezervasyon.dat",ios::binary);
	
	oku.seekg(0,ios::end);
	int kayitsayisi=oku.tellg()/sizeof(rez);
	
    cout << "========== REZERVASYON SILME ==========" << endl;
    cout << "Sileceginiz Rezervasyonun TC No'sunu Giriniz: ";
    cin>>tcno;

    ofstream y_dosya("Yedek.dat",ios::binary);
    oku.seekg(0,ios::beg);
    
    for(int i=0;i<kayitsayisi;i++)
    {
        oku.read((char*)&rez, sizeof(rez));
			
        if(strcmp(rez.tc_no,tcno)==0)
        {
            cout << "\n=== BULUNAN REZERVASYON ===" << endl;
            cout << "Adi Soyadi: "<< rez.ad << " " << rez.soyad << endl;
            cout << "TC No: "<< rez.tc_no << endl;
            cout << "Oda No: "<< rez.oda_no << endl;
            cout << "Giris Tarihi: "<< rez.giris_tarihi << endl;
            cout << "Cikis Tarihi: "<< rez.cikis_tarihi << endl;
            cout << "Kisi Sayisi: "<< rez.kisi_sayisi << endl;
            cout << "Telefon: "<< rez.telefon << endl;
  				  
            cout << "\nBu rezervasyonu silmek istediginize emin misiniz? [E/H]: ";
            secim=getche();
            
            if(secim == 'H' || secim == 'h')
            {      
                
                y_dosya.write((char*)&rez, sizeof(rez));
                cout << "\nSilme islemi iptal edildi." << endl;
            }
            if(secim=='e'||secim=='E')
            {
                var=true;
                cout << "\nRezervasyon siliniyor..." << endl;
            }
        }
        else
        {
            
            y_dosya.write((char*)&rez, sizeof(rez));
        }
    }
    
    oku.close();
    y_dosya.close();
    
    if(var)
    {
        remove("rezervasyon.dat");
        rename("Yedek.dat","rezervasyon.dat");
        cout << "Rezervasyon basariyla silindi." << endl;
    }
    else
    {
        remove("Yedek.dat");
        if(strlen(tcno) > 0 && !var)
            cout << "\nBu TC No'ya ait rezervasyon bulunamadi." << endl;
    }
}

void RezervasyonDuzenle()
{
	system("cls");
	char tcno[12];
    char secim= ' ';
    bool var=false;
     
    ifstream oku("rezervasyon.dat",ios::binary);
	
	oku.seekg(0,ios::end);
	int kayitsayisi=oku.tellg()/sizeof(rez);
		
    cout << "========== REZERVASYON DUZENLEME ==========" << endl;
    cout << "Duzenleyeceginiz Rezervasyonun TC No'sunu Giriniz: ";
    cin>>tcno;

    ofstream y_dosya("Yedek.dat",ios::binary);
    oku.seekg(0,ios::beg);
    
    for(int i=0;i<kayitsayisi;i++)
    {
        oku.read((char*)&rez, sizeof(rez));
			
        if(strcmp(rez.tc_no,tcno)==0)
        {
            cout << "\n=== BULUNAN REZERVASYON ===" << endl;
            cout << "Adi Soyadi: "<< rez.ad << " " << rez.soyad << endl;
            cout << "TC No: "<< rez.tc_no << endl;
            cout << "Oda No: "<< rez.oda_no << endl;
            cout << "Giris Tarihi: "<< rez.giris_tarihi << endl;
            cout << "Cikis Tarihi: "<< rez.cikis_tarihi << endl;
            cout << "Kisi Sayisi: "<< rez.kisi_sayisi << endl;
            cout << "Telefon: "<< rez.telefon << endl;
                 
            cout << "\nBu rezervasyonu duzenlemek istediginize emin misiniz? [E/H]: ";
            secim=getche();
            
            if(secim == 'E' || secim == 'e')
            {
                var=true;
                system("cls");
                cout << "========== YENI BILGILERI GIRIN ==========" << endl;
                cout << "Musteri Adi [" << rez.ad << "]: ";
                cin>> rez.ad;
                cout << "Musteri Soyadi [" << rez.soyad << "]: ";
                cin>> rez.soyad;
                cout << "TC Kimlik No (11 haneli) [" << rez.tc_no << "]: ";
                cin>> rez.tc_no;
                cout << "Oda No [" << rez.oda_no << "]: ";
                cin>> rez.oda_no;
                cout << "Giris Tarihi (GG/AA/YYYY) [" << rez.giris_tarihi << "]: ";
                cin>> rez.giris_tarihi;
                cout << "Cikis Tarihi (GG/AA/YYYY) [" << rez.cikis_tarihi << "]: ";
                cin>> rez.cikis_tarihi;
                cout << "Kisi Sayisi [" << rez.kisi_sayisi << "]: ";
                cin>> rez.kisi_sayisi;
                cout << "Telefon No [" << rez.telefon << "]: ";
                cin>> rez.telefon;
		  
                y_dosya.write((char*)&rez, sizeof(rez));
                cout << "\nRezervasyon bilgileri guncellendi." << endl;
            }
            else
            {
                y_dosya.write((char*)&rez, sizeof(rez));
            }
        }
        else
        {
            y_dosya.write((char*)&rez, sizeof(rez));
        }
    }
    
    oku.close();
    y_dosya.close();
    
    if(var)
    {
        remove("rezervasyon.dat");
        rename("Yedek.dat","rezervasyon.dat");
        cout << "Rezervasyon basariyla duzenlendi." << endl;
    }
    else
    {
        remove("Yedek.dat");
        if(strlen(tcno) > 0 && !var)
            cout << "\nBu TC No'ya ait rezervasyon bulunamadi veya duzenleme iptal edildi." << endl;
    }
}
