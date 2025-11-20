package com.asistencia.asistencia.repository;

import com.asistencia.asistencia.model.registre;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Timestamp;
import java.util.List;

@Repository
public class registreRepository {

    @Autowired
    private JdbcTemplate jdbcTemplate;

    private final RowMapper<registre> registreRowMapper = new RowMapper<registre>() {
        @Override
        public registre mapRow(ResultSet rs, int rowNum) throws SQLException {
            registre registre = new registre();
            registre.setIdRegistre(rs.getInt("id_registre"));
            registre.setIdTargeta(rs.getInt("id_targeta"));
            registre.setIdDispositiu(rs.getInt("id_dispositiu"));
            
            Timestamp dataHoraTimestamp = rs.getTimestamp("data_hora");
            if (dataHoraTimestamp != null) {
                registre.setDataHora(dataHoraTimestamp.toLocalDateTime());
            }
            
            registre.setTipusRegistre(rs.getString("tipus_registre"));
            registre.setConfirmat(rs.getBoolean("confirmat"));
            
            Timestamp dataCreacioTimestamp = rs.getTimestamp("data_creacio");
            if (dataCreacioTimestamp != null) {
                registre.setDataCreacio(dataCreacioTimestamp.toLocalDateTime());
            }
            
            return registre;
        }
    };

    public List<registre> findAll() {
        String sql = "SELECT * FROM registres ORDER BY data_hora DESC";
        return jdbcTemplate.query(sql, registreRowMapper);
    }

}