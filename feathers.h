// Chestnut crown, buff breast and folded wings with purple identification stripe.
static Color plumage(const char *n){
 if(strstr(n,"glint"))return WHITE;
 if(strstr(n,"eye")||strstr(n,"bib"))return COL(30,26,41);
 if(strstr(n,"cheek")||strstr(n,"belly"))return COL(255,230,183);
 if(strstr(n,"nose")||strstr(n,"foot")||strstr(n,"shin"))return COL(243,157,49);
 if(strstr(n,"stripe"))return COL(198,141,255);
 if(strstr(n,"cap"))return COL(119,65,47);
 if(strstr(n,"wing")||strstr(n,"back"))return COL(135,82,65);
 if(strstr(n,"tail")||strstr(n,"tip"))return COL(78,55,69);
 return COL(201,146,96);
}
static void oval(const double *s,Color c){
 rlPushMatrix();rlScalef(s[0],s[1],s[2]);DrawSphereEx(V(0,0,0),1,14,20,c);rlPopMatrix();
}
