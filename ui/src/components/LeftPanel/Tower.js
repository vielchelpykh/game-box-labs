import styles from "./Tower.module.css";
import blockImg from "../../images/block.svg";
import arrowImg from "../../images/arrow.svg";
import TowerButtons from "./towerButtons/TowerButtons";
import { useState } from "react";

function Tower({ className }) {
  const [openedTower, setOpenedTower] = useState(false);

  const viewActionsWithTower = () => {
    setOpenedTower(!openedTower);
  };

  return (
    <div
      onClick={viewActionsWithTower}
      className={
        openedTower
          ? `${styles.active} ${className} ${styles.towerButton}`
          : `${styles.main} ${className} ${styles.towerButton}`
      }
    >
      <div className={styles.towerButton}>
        <div className={styles.towerHeader}>
          <div className={styles.towerContent}>
            <img src={blockImg} alt="block" />
            <div className={styles.towerInfo}>
              <h3>Tower #1</h3>
              <span>12 blocks</span>
            </div>
          </div>
          <img src={arrowImg} alt="arrow for open and close tower's actions" />
        </div>
        {/* {true ? 1 : 2}  тернарный оператор для добавления кнопко вынесни каждую кнопку в отедльный компоне или файл и вернуть компонент кнопок */}
        {openedTower ? <TowerButtons /> : <></>}
      </div>
    </div>
  );
}

export default Tower;
