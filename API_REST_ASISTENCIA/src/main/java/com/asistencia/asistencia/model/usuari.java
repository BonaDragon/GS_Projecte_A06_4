package com.asistencia.asistencia.model;

import java.time.LocalDate;

public class usuari {
    private Integer idUsuari;
    private String tipusUsuari;
    private String nom;
    private String cognoms;
    private String email;
    private String telefon;
    private LocalDate dataAlta;
    private Boolean actiu;
    private Integer idCurs;

    public usuari() {
    }

    public usuari(Integer idUsuari, String tipusUsuari, String nom, String cognoms, String email, String telefon,
                 LocalDate dataAlta, Boolean actiu, Integer idCurs) {
        this.idUsuari = idUsuari;
        this.tipusUsuari = tipusUsuari;
        this.nom = nom;
        this.cognoms = cognoms;
        this.email = email;
        this.telefon = telefon;
        this.dataAlta = dataAlta;
        this.actiu = actiu;
        this.idCurs = idCurs;
    }

    public Integer getIdUsuari() {
        return idUsuari;
    }

    public void setIdUsuari(Integer idUsuari) {
        this.idUsuari = idUsuari;
    }

    public String getTipusUsuari() {
        return tipusUsuari;
    }

    public void setTipusUsuari(String tipusUsuari) {
        this.tipusUsuari = tipusUsuari;
    }

    public String getNom() {
        return nom;
    }

    public void setNom(String nom) {
        this.nom = nom;
    }

    public String getCognoms() {
        return cognoms;
    }

    public void setCognoms(String cognoms) {
        this.cognoms = cognoms;
    }

    public String getEmail() {
        return email;
    }

    public void setEmail(String email) {
        this.email = email;
    }

    public String getTelefon() {
        return telefon;
    }

    public void setTelefon(String telefon) {
        this.telefon = telefon;
    }

    public LocalDate getDataAlta() {
        return dataAlta;
    }

    public void setDataAlta(LocalDate dataAlta) {
        this.dataAlta = dataAlta;
    }

    public Boolean getActiu() {
        return actiu;
    }

    public void setActiu(Boolean actiu) {
        this.actiu = actiu;
    }

    public Integer getIdCurs() {
        return idCurs;
    }

    public void setIdCurs(Integer idCurs) {
        this.idCurs = idCurs;
    }

    @Override
    public String toString() {
        return "Usuari [idUsuari=" + idUsuari + ", tipusUsuari=" + tipusUsuari + ", nom=" + nom + ", cognoms="
                + cognoms + ", email=" + email + ", telefon=" + telefon + ", dataAlta=" + dataAlta + ", actiu=" + actiu
                + ", idCurs=" + idCurs + "]";
    }
}
