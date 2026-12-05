import styles from "./towerButtons.module.css";
import trash from "../../../images/trash.svg";

function ClearTower() {
  return (
    <button className={`${styles.button} ${styles.delete}`}>
      <img src={trash} alt="delete tower icon" />
      <span>Clear Tower</span>
    </button>
  );
}

export default ClearTower;
