//
// Created by rubenoliveira on 22/02/25.
//

#include <string>
#include "xmlReader.h"
#include "tinyxml2.h"
#include <vector>
#include <iostream>

using namespace std;
using namespace tinyxml2;

//Parse group
Group parseGroup(XMLElement* element_group) {
    Group g;
    if (element_group) {
        XMLElement* child_element = element_group->FirstChildElement();
        //set the name of the group
        string name = element_group->Attribute("name") ? element_group->Attribute("name") : "";
        g.name = name;
        //check group elements
        while (child_element != nullptr) {
            //if there is a subgroup
            if (strcmp(child_element->Name(), "group") == 0) {
                Group subgroup;
                subgroup = parseGroup(child_element);
                g.subgroups.push_back(subgroup);
            }
            //Parse Models
            else if (strcmp(child_element->Name(), "models") == 0) {
                Model m;
                XMLElement* model_element = child_element->FirstChildElement();
                int atrib = 0;
                while (model_element != nullptr) {
                    if ((strcmp(model_element->Name(), "model") == 0)) {
                        const char* file = model_element->Attribute("file");
                        m.file = file;
                        atrib++;
                    }
                    else if ((strcmp(model_element->Name(), "color") == 0)) {
                            if (model_element != nullptr) {
                            float r = (float)atoi(model_element->Attribute("r")) / 255;
                            float g = (float)atoi(model_element->Attribute("g")) / 255;
                            float b = (float)atoi(model_element->Attribute("b")) / 255;


                            m.r = r;
                            m.g = g;
                            m.b = b;
                            atrib++;
                            }
                        }
                    model_element = model_element->NextSiblingElement();
                }
                if(atrib == 1){
                    m.r = 1.0;
                    m.g = 1.0;
                    m.b = 1.0;
                }
                g.models.push_back(m);
            }
            //Parse Transformations
            else if (strcmp(child_element->Name(), "transform") == 0) {
                XMLElement* element_transform = child_element->FirstChildElement();
                Transformation tr;
                Curve curve;
                while (element_transform != nullptr) {
                    if (strcmp(element_transform->Name(), "translate") == 0) {

                        if (element_transform->Attribute("time")) {
                            tr.type = "timed_translation";
                            tr.t.time = atof(element_transform->Attribute("time"));

                            string aux = element_transform->Attribute("align") ? element_transform->Attribute("align") : "false";

                            if (aux == "true")
                                tr.t.aligned = true;
                            else
                                tr.t.aligned = false;

                            //points for catmull-rom curve
                            XMLElement* point_element = element_transform->FirstChildElement();
                            if (strcmp(point_element->Name(), "point") == 0) {
                                while (point_element != nullptr) {
                                    float x, y, z;
                                    Point pt;
                                    x = point_element->Attribute("x") ? atof(point_element->Attribute("x")) : 0;
                                    y = point_element->Attribute("y") ? atof(point_element->Attribute("y")) : 0;
                                    z = point_element->Attribute("z") ? atof(point_element->Attribute("z")) : 0;

                                    pt = { x, y, z };
                                    curve.control_points.push_back(pt);

                                    point_element = point_element->NextSiblingElement();
                                }
                                tr.t.c = curve;
                            }
                                                        
                        }

                        else{
                            tr.type = "translate";
                            tr.t.time = -1;
                            tr.t.aligned = false;
                            tr.t.x = atof(element_transform->Attribute("x"));
                            tr.t.y = atof(element_transform->Attribute("y"));
                            tr.t.z = atof(element_transform->Attribute("z"));
                        }
                        
                    }
                    else if (strcmp(element_transform->Name(), "rotate") == 0) {

                        //if rotation uses time
                        if (element_transform->Attribute("time")) {
                            tr.type = "timed_rotation";
                            tr.r.time = atof(element_transform->Attribute("time"));
                        }
                        //if rotation uses angle
                        else {
                            tr.type = "rotate";
                            tr.r.time = -1;
                            tr.r.angle = atof(element_transform->Attribute("angle"));                            
                        }        

                        tr.r.x = atoi(element_transform->Attribute("x"));
                        tr.r.y = atoi(element_transform->Attribute("y"));
                        tr.r.z = atoi(element_transform->Attribute("z"));
                    }
                    else if (strcmp(element_transform->Name(), "scale") == 0) {
                        tr.type = "scale";
                        tr.s.x = atof(element_transform->Attribute("x"));
                        tr.s.y = atof(element_transform->Attribute("y"));
                        tr.s.z = atof(element_transform->Attribute("z"));
                    }
                    g.transf.push_back(tr);
                    element_transform = element_transform->NextSiblingElement();
                }
            }
            child_element = child_element->NextSiblingElement();
        }
    }
    return g;
}

bool readfile(const string& caminhoArquivo, Scene& cena) {
    XMLDocument doc;
    auto a = caminhoArquivo.c_str();
    XMLError error = doc.LoadFile(caminhoArquivo.c_str());
    if (error != XML_SUCCESS) {
        printf("Erro ao carregar XML: %s", doc.ErrorStr());
        return false;
    }
    XMLElement* raiz = doc.RootElement();
    if (!raiz) {
        printf("Erro: Elemento raiz não encontrado no XML.");
        return false;
    }


    // Parse window dimensions
    XMLElement* janela = raiz->FirstChildElement("window");
    if (janela) {
        janela->QueryIntAttribute("width", &cena.width);
        janela->QueryIntAttribute("height", &cena.height);
    } else {
        printf( "Aviso: Elemento <window> não encontrado. Usando valores padrão.");
    }

    // Parse camera settings
    XMLElement* camera = raiz->FirstChildElement("camera");
    if (camera) {
        XMLElement* pos = camera->FirstChildElement("position");
        if (pos) {
            pos->QueryFloatAttribute("x", &cena.cameras.p.x);
            pos->QueryFloatAttribute("y", &cena.cameras.p.y);
            pos->QueryFloatAttribute("z", &cena.cameras.p.z);
        }

        XMLElement* lookAt = camera->FirstChildElement("lookAt");
        if (lookAt) {
            lookAt->QueryFloatAttribute("x", &cena.cameras.l.x);
            lookAt->QueryFloatAttribute("y", &cena.cameras.l.y);
            lookAt->QueryFloatAttribute("z", &cena.cameras.l.z);
        }

        XMLElement* up = camera->FirstChildElement("up");
        if (up) {
            up->QueryFloatAttribute("x", &cena.cameras.up1.x);
            up->QueryFloatAttribute("y", &cena.cameras.up1.y);
            up->QueryFloatAttribute("z", &cena.cameras.up1.z);
        }

        XMLElement* projection = camera->FirstChildElement("projection");
        if (projection) {
            projection->QueryFloatAttribute("fov", &cena.cameras.pj.fov);
            projection->QueryFloatAttribute("near", &cena.cameras.pj.near);
            projection->QueryFloatAttribute("far", &cena.cameras.pj.far);
        }
    } else {
        printf( "Aviso: Elemento <camera> não encontrado.");
    }

    // Parse group
    XMLElement* group = raiz->FirstChildElement("group");
    cena.g = parseGroup(group);

    return true;
}

