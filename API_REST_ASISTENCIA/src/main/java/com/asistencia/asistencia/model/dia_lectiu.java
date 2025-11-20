package com.asistencia.asistencia.model;

public class dia_lectiu {
    private Integer idDiaLectiu;
    private Integer idCurs;
    private java.time.LocalDate data;
    private Boolean esLectiu;

    public dia_lectiu() {
    }

    public dia_lectiu(Integer idDiaLectiu, Integer idCurs, java.time.LocalDate data, Boolean esLectiu) {
        this.idDiaLectiu = idDiaLectiu;
        this.idCurs = idCurs;
        this.data = data;
        this.esLectiu = esLectiu;
    }

    public Integer getIdDiaLectiu() {
        return idDiaLectiu;
    }

    public void setIdDiaLectiu(Integer idDiaLectiu) {
        this.idDiaLectiu = idDiaLectiu;
    }

    public Integer getIdCurs() {
        return idCurs;
    }

    public void setIdCurs(Integer idCurs) {
        this.idCurs = idCurs;
    }

    public java.time.LocalDate getData() {
        return data;
    }

    public void setData(java.time.LocalDate data) {
        this.data = data;
    }

    public Boolean getEsLectiu() {
        return esLectiu;
    }

    public void setEsLectiu(Boolean esLectiu) {
        this.esLectiu = esLectiu;
    }

    @Override
    public String toString() {
        return "DiaLectiu [idDiaLectiu=" + idDiaLectiu + ", idCurs=" + idCurs + ", data=" + data + ", esLectiu="
                + esLectiu + "]";
    }
}
