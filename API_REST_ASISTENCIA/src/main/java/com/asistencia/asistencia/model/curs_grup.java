package com.asistencia.asistencia.model;

import java.time.LocalDate;

public class curs_grup {
    private Integer idCurs;
    private String nomCurs;
    private String descripcio;
    private LocalDate dataInici;
    private LocalDate dataFi;
    private Boolean actiu;

    public curs_grup() {
    }

    public curs_grup(Integer idCurs, String nomCurs, String descripcio, LocalDate dataInici, LocalDate dataFi, Boolean actiu) {
        this.idCurs = idCurs;
        this.nomCurs = nomCurs;
        this.descripcio = descripcio;
        this.dataInici = dataInici;
        this.dataFi = dataFi;
        this.actiu = actiu;
    }

    public Integer getIdCurs() {
        return idCurs;
    }

    public void setIdCurs(Integer idCurs) {
        this.idCurs = idCurs;
    }

    public String getNomCurs() {
        return nomCurs;
    }

    public void setNomCurs(String nomCurs) {
        this.nomCurs = nomCurs;
    }

    public String getDescripcio() {
        return descripcio;
    }

    public void setDescripcio(String descripcio) {
        this.descripcio = descripcio;
    }

    public LocalDate getDataInici() {
        return dataInici;
    }

    public void setDataInici(LocalDate dataInici) {
        this.dataInici = dataInici;
    }

    public LocalDate getDataFi() {
        return dataFi;
    }

    public void setDataFi(LocalDate dataFi) {
        this.dataFi = dataFi;
    }

    public Boolean getActiu() {
        return actiu;
    }

    public void setActiu(Boolean actiu) {
        this.actiu = actiu;
    }

    @Override
    public String toString() {
        return "CursoGrup [idCurs=" + idCurs + ", nomCurs=" + nomCurs + ", descripcio=" + descripcio + ", dataInici="
                + dataInici + ", dataFi=" + dataFi + ", actiu=" + actiu + "]";
    }
}